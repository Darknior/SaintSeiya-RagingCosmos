// Forced boss ultras at 80, 60, 40 and 20 percent remaining health.
// Per-entity counters preserve crossed thresholds even if health rises again.
// Only models with a dedicated, protected ultra are eligible.
int goldThresholdBoss(void model)
{
    return model=="aldebaran" || model=="gemini" || model=="deathmask" ||
           model=="aiolia" || model=="shaka" || model=="milo" ||
           model=="Shura" || model=="shura" || model=="camus" || model=="aphrodite";
}

void goldUltraThresholds(void actor)
{
    void model = getentityproperty(actor, "defaultname");
    if(!goldThresholdBoss(model) || !getentityproperty(actor, "boss") ||
       getentityproperty(actor, "dead") || openborvariant("game_paused"))return;

    int hp = getentityproperty(actor, "health");
    int maximum = getentityproperty(actor, "maxhealth");
    if(hp <= 0 || maximum <= 0)return;

    int crossed = getentityvar(actor, "goldThresholdCrossed");
    int fired = getentityvar(actor, "goldThresholdFired");
    if(crossed == NULL())crossed = 0;
    if(fired == NULL())fired = 0;
    // Keep every threshold queued exactly once, including a multi-threshold hit.
    if(crossed < 1 && hp * 100 <= maximum * 80)crossed = 1;
    if(crossed < 2 && hp * 100 <= maximum * 60)crossed = 2;
    if(crossed < 3 && hp * 100 <= maximum * 40)crossed = 3;
    if(crossed < 4 && hp * 100 <= maximum * 20)crossed = 4;
    setentityvar(actor, "goldThresholdCrossed", crossed);

    int now = openborvariant("elapsed_time");
    int anim = getentityproperty(actor, "animationID");
    int ultra = openborconstant("ANI_FREESPECIAL6");
    int twoUltras = model=="shaka" || model=="milo";
    if(anim == ultra || (twoUltras && anim == openborconstant("ANI_FREESPECIAL5"))){
        // Only the threshold dispatcher may authorize an ultra. The model's
        // unreachable native energy cost also prevents ordinary AI selection.
        if(getentityvar(actor, "goldThresholdPermit") != anim){
            setidle(actor, openborconstant("ANI_IDLE"));
            changeentityproperty(actor, "velocity", 0, 0, 0);
            return;
        }
        // Keep a brief recovery window even when a hit skipped several thresholds.
        setentityvar(actor, "goldThresholdReadyAt", now + openborvariant("game_speed"));
        return;
    }
    if(getentityvar(actor, "goldThresholdPermit") != NULL()){
        setentityvar(actor, "goldThresholdPermit", NULL());
    }
    if(getentityvar(actor, "goldUltraGuard"))return;
    if(fired >= crossed || fired >= 4 || getentityvar(actor, "goldThresholdReadyAt") > now)return;

    // Never cut a cinematic, grab, fall, frozen state, airborne move or rise attack.
    // Grounded hitstun is allowed so a player cannot stunlock a pending ultra.
    if(getglobalvar("lockButton")==1 || getglobalvar("line1") ||
       getentityproperty(actor, "link") ||
       getentityproperty(actor, "aiflag", "frozen") ||
       getentityproperty(actor, "aiflag", "falling") ||
       getentityproperty(actor, "aiflag", "drop") ||
       getentityproperty(actor, "aiflag", "jumping") ||
       getentityproperty(actor, "tossv") != 0 ||
       getentityproperty(actor, "y") > getentityproperty(actor, "base") ||
       anim == openborconstant("ANI_SPAWN") ||
       anim == openborconstant("ANI_RISE") ||
       anim == openborconstant("ANI_RISEATTACK") ||
       anim == openborconstant("ANI_FOLLOW1"))return;
    if(getentityproperty(actor, "attacking") &&
       !getentityproperty(actor, "aiflag", "inpain"))return;

    // Face the closest living player. For Shaka and Milo, choose the first
    // automatic ultra by range, then alternate their two ultras at each threshold.
    float x = getentityproperty(actor, "x");
    float z = getentityproperty(actor, "z");
    float nearest = -1;
    float targetX = x;
    int i;
    for(i=0; i<openborvariant("maxplayers"); i++){
        void hero = getplayerproperty(i, "entity");
        if(hero==NULL() || !getentityproperty(hero, "exists") ||
           getentityproperty(hero, "dead") || getentityproperty(hero, "health")<=0)continue;
        float dx = getentityproperty(hero, "x") - x;
        float dz = getentityproperty(hero, "z") - z;
        float distance = dx*dx + dz*dz;
        if(nearest<0 || distance<nearest){
            nearest = distance;
            targetX = x + dx;
        }
    }
    if(nearest < 0)return;
    float gap = targetX - x;
    if(gap < 0)gap = -gap;
    if(twoUltras){
        int lastUltra = getentityvar(actor, "goldThresholdLastUltra");
        if(lastUltra == openborconstant("ANI_FREESPECIAL6")){
            ultra = openborconstant("ANI_FREESPECIAL5");
        }else if(lastUltra == openborconstant("ANI_FREESPECIAL5")){
            ultra = openborconstant("ANI_FREESPECIAL6");
        }else if((model=="shaka" && gap>=300) || (model=="milo" && gap>=250)){
            ultra = openborconstant("ANI_FREESPECIAL5");
        }
    }
    if(!getentityproperty(actor, "animvalid", ultra))return;

    // performattack is a scripted, free trigger: no natural AI MP requirement.
    // Clear ordinary grounded hitstun and momentum before the warning animation.
    setidle(actor, openborconstant("ANI_IDLE"));
    changeentityproperty(actor, "aiflag", "inpain", 0);
    changeentityproperty(actor, "velocity", 0, 0, 0);
    if(targetX != x)changeentityproperty(actor, "direction", targetX > x);
    setentityvar(actor, "goldThresholdPermit", ultra);
    performattack(actor, ultra, 0);
    if(getentityproperty(actor, "animationID") == ultra){
        setentityvar(actor, "goldThresholdFired", fired + 1);
        if(twoUltras)setentityvar(actor, "goldThresholdLastUltra", ultra);
    }else{
        setentityvar(actor, "goldThresholdPermit", NULL());
    }
}

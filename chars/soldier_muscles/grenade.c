void main()
{
    void guard = getlocalvar("self");
    int anim = getentityproperty(guard,"animationID");
    if(anim != openborconstant("ANI_IDLE") && anim != openborconstant("ANI_WALK")) return;
    if(getentityproperty(guard,"link") != NULL() || getentityproperty(guard,"aiflag","falling")) return;
    int now = openborvariant("elapsed_time");
    if(now < getentityvar(guard,"next_grenade")) return;
    float x = getentityproperty(guard,"x");
    float z = getentityproperty(guard,"z");
    float screenX = x - openborvariant("xpos");
    if(screenX < 20 || screenX > openborvariant("hResolution")-20) return;
    void victim = NULL();
    float best = 326;
    int i;
    for(i=0; i<4; i++){
        void hero = getplayerproperty(i,"entity");
        if(hero == NULL() || getentityproperty(hero,"health") <= 0) continue;
        float dx = getentityproperty(hero,"x") - x;
        float dz = getentityproperty(hero,"z") - z;
        if(dx<0) dx=-dx;
        if(dz<0) dz=-dz;
        if(dz > 46) continue;
        if(dx < 160) return;
        if(dx < best && !getentityproperty(hero,"aiflag","falling")){
            best = dx;
            victim = hero;
        }
    }
    if(victim == NULL()) return;
    setentityvar(guard,"next_grenade",now + 4*openborvariant("game_speed"));
    setentityvar(guard,"grenade_x",getentityproperty(victim,"x"));
    setentityvar(guard,"grenade_z",getentityproperty(victim,"z"));
    changeentityproperty(guard,"direction",getentityproperty(victim,"x") > x);
    changeentityproperty(guard,"velocity",0,0,0);
    performattack(guard,openborconstant("ANI_FOLLOW2"),0);
}

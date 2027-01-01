#import "data/scripts/library/live_entity.c"

void carryWrestlerTarget(void wrestler,int frame)
{
    void target = getentityproperty(wrestler,"link");
    if(target == NULL()){
        // Native dothrow preserves ANI_THROW's current frame when it releases the link.
        if(frame >= 10 && getentityvar(wrestler,"wrestler_carried")){
            void released = liveEntity(getentityvar(wrestler,"wrestler_carried"));
            setentityvar(wrestler,"wrestler_carried",NULL());
            // Handle ATTACK_FORCE_LAND_AUTO for the wrestler's own throw.
            if(released != NULL() && getentityproperty(released,"damage_on_landing") == -1){
                // Native throws go backwards. Release in front of the hands, keeping the arc.
                int forward = getentityproperty(wrestler,"direction") ? 1 : -1;
                float launchSpeed = getentityproperty(released,"xdir");
                if(launchSpeed < 0)launchSpeed = -launchSpeed;
                changeentityproperty(released,"x",getentityproperty(wrestler,"x") + 24*forward);
                changeentityproperty(released,"direction",forward < 0);
                changeentityproperty(released,"velocity",launchSpeed*forward,getentityproperty(released,"zdir"),getentityproperty(released,"tossv"));
                changeentityproperty(released,"damage_on_landing",getentityproperty(wrestler,"throwdamage"));
            }
        }
        return;
    }
    if(frame < 1 || frame > 9)return;

    float x = getentityproperty(wrestler,"x");
    float z = getentityproperty(wrestler,"z");
    float y = getentityproperty(wrestler,"a");
    int direction = 1;
    if(!getentityproperty(wrestler,"direction"))direction = -1;
    int carriedPose = openborconstant("ANI_FOLLOW49");
    int horizontal = getentityproperty(target,"animvalid",carriedPose);
    if(horizontal && getentityproperty(target,"animationID") != carriedPose){
        changeentityproperty(target,"animation",carriedPose);
    }

    float height = 58;
    if(horizontal)height = 118;
    if(frame >= 2){
        height = 91 + (frame % 2)*2;
        if(horizontal)height = 141 + (frame % 2)*2;
        float screenX = x - openborvariant("xpos");
        float width = openborvariant("hresolution");
        int step = direction;
        if(screenX < 55)step = 1;
        if(screenX > width - 55)step = -1;
        changeentityproperty(wrestler,"velocity",0.26*step,0,0);
        setentityvar(wrestler,"wrestler_carried",target);
    }
    // Move forward in depth without changing the apparent lift height.
    if(horizontal)changeentityproperty(target,"position",x - direction*3,z + 2,y + height + 5);
    else changeentityproperty(target,"position",x - direction*3,z - 3,y + height);
}

void main()
{
    void wrestler = getlocalvar("self");
    int anim = getentityproperty(wrestler,"animationID");
    int attack = openborconstant("ANI_ATTACK1");
    int idle = openborconstant("ANI_IDLE");
    int walk = openborconstant("ANI_WALK");
    if(getentityproperty(wrestler,"dead"))return;
    if(anim == openborconstant("ANI_THROW")){
        carryWrestlerTarget(wrestler,getentityproperty(wrestler,"animpos"));
        return;
    }
    if(getentityvar(wrestler,"wrestler_carried")){
        setentityvar(wrestler,"wrestler_carried",NULL());
    }
    if(getentityproperty(wrestler,"link"))return;
    // Leave entry drops, scripted positioning and knockdowns to the engine.
    if(getentityproperty(wrestler,"a") > getentityproperty(wrestler,"base") + 2 ||
       getentityproperty(wrestler,"aiflag","falling"))return;
    if(anim != attack && anim != idle && anim != walk &&
       anim != openborconstant("ANI_BACKWALK") && anim != openborconstant("ANI_RUN"))return;

    int frame = getentityproperty(wrestler,"animpos");
    if(anim == attack && frame != 1)return;

    float x = getentityproperty(wrestler,"x");
    float z = getentityproperty(wrestler,"z");
    float y = getentityproperty(wrestler,"a");
    float dx = 0;
    float dz = 0;
    float best = 10000000;
    void target = NULL();
    int index;
    for(index = 0; index < openborvariant("maxplayers"); index++){
        void hero = getplayerproperty(index,"entity");
        if(hero == NULL() || getentityproperty(hero,"health") <= 0 ||
           getentityproperty(hero,"dead"))continue;

        float hx = getentityproperty(hero,"x") - x;
        float hz = getentityproperty(hero,"z") - z;
        float distance = hx*hx + hz*hz*2;
        if(distance >= best)continue;

        target = hero;
        best = distance;
        dx = hx;
        dz = hz;
    }
    if(target == NULL())return;

    float dy = getentityproperty(target,"a") - y;
    int inReach = dx >= -39 && dx <= 39 && dz >= -24 && dz <= 24 && dy >= -4 && dy <= 4;
    int available = !getentityproperty(target,"link") && !getentityproperty(target,"nograb") &&
                    !getentityproperty(target,"aiflag","invincible") &&
                    !getentityproperty(target,"aiflag","falling") &&
                    getentityproperty(target,"vulnerable");

    if(anim == attack){
        if(inReach && available){
            // Build 7735 uses 1 for DOGRAB_ADJUSTCHECK_FALSE.
            // ATTACK1 telegraphs the reach; the engine owns the link and throw.
            changeentityproperty(wrestler,"direction",dx >= 0);
            dograb(wrestler,target,1);
        }
        return;
    }

    if(inReach && available){
        changeentityproperty(wrestler,"direction",dx >= 0);
        changeentityproperty(wrestler,"velocity",0,0,0);
        performattack(wrestler,attack,0);
        return;
    }

    // Try a kick at mid range. A missed roll lets him close for the grab.
    float gap = dx;
    if(gap < 0)gap = -gap;
    if(gap > 100)setentityvar(wrestler,"kickChecked",NULL());
    if(gap > 40 && gap <= 90 && dz >= -20 && dz <= 20 && dy >= -4 && dy <= 4 &&
       available && !getentityvar(wrestler,"kickChecked")){
        setentityvar(wrestler,"kickChecked",1);
        if(rand()%2 == 0){
            changeentityproperty(wrestler,"direction",dx >= 0);
            changeentityproperty(wrestler,"velocity",0,0,0);
            performattack(wrestler,openborconstant("ANI_ATTACK2"),0);
            return;
        }
    }
    float vx = 0;
    float vz = 0;
    if(dx > 30)vx = 1.15;
    if(dx < -30)vx = -1.15;
    if(dz > 7)vz = 0.65;
    if(dz < -7)vz = -0.65;
    if(vx != 0 || vz != 0){
        if(dx > 0)changeentityproperty(wrestler,"direction",1);
        if(dx < 0)changeentityproperty(wrestler,"direction",0);
        if(anim == idle)changeentityproperty(wrestler,"animation",walk);
    }
    changeentityproperty(wrestler,"velocity",vx,vz,0);
}

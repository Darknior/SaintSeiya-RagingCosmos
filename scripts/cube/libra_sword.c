#import "data/scripts/library/live_entity.c"

int libraCubeReady()
{
    int index;
    for(index = 0; index < openborvariant("ent_max"); index++){
        void entity = getentity(index);
        if(entity == NULL())continue;
        if(!getentityproperty(entity, "exists"))continue;
        if(getentityproperty(entity, "defaultname") != "cube")continue;
        return getentityproperty(entity, "health") == 1;
    }
    return 0;
}

void main()
{
    if(!openborvariant("in_level") || openborvariant("game_paused"))return;
    void sword = getlocalvar("self");
    if(getentityvar(sword, "libra_home_x") == NULL()){
        setentityvar(sword, "libra_home_x", getentityproperty(sword, "x"));
        setentityvar(sword, "libra_home_z", getentityproperty(sword, "z"));
    }

    void owner = liveEntity(getentityvar(sword, "libra_owner"));
    if(owner != NULL()){
        if(getentityproperty(owner, "health") > 0){
            int direction = getentityproperty(owner, "direction");
            // Hand positions are relative to the pivot of each Shiryu sprite.
            int animation = getentityproperty(owner, "animationID");
            int frame = getentityproperty(owner, "animpos");
            int handX = 33;
            int handY = 90;
            if(animation == openborconstant("ANI_IDLE2")){
                handX = 25;
                handY = 76;
            }
            if(animation == openborconstant("ANI_WALK") || animation == openborconstant("ANI_WALK2")){
                handX = 22;
                handY = 79;
                if(frame == 2 || frame == 3)handX = 26;
            }
            if(animation == openborconstant("ANI_RUN")){
                handX = 24;
                handY = 79;
            }
            if(animation == openborconstant("ANI_FOLLOW2")){
                handY = 85;
                handX = 32;
                if(frame == 0){
                    handX = 30;
                    handY = 79;
                }
                if(frame == 2)handX = 84;
                if(frame == 3)handX = 95;
            }
            changeentityproperty(sword, "direction", direction);
            changeentityproperty(sword, "position",
                getentityproperty(owner, "x") + handX * (2 * direction - 1),
                getentityproperty(owner, "z") + 1,
                getentityproperty(owner, "a") + handY);
            return;
        }
        setentityvar(owner, "libra_sword_equipped", NULL());
    }

    if(getentityvar(sword, "libra_owner") != NULL()){
        setentityvar(sword, "libra_owner", NULL());
        changeentityproperty(sword, "setlayer", 1);
        changeentityproperty(sword, "position", getentityvar(sword, "libra_home_x"),
            getentityvar(sword, "libra_home_z"), 0);
    }

    if(getglobalvar("line1") || getglobalvar("lockButton") == 1)return;
    int index;
    for(index = 0; index < openborvariant("maxplayers"); index++){
        void fighter = liveEntity(getplayerproperty(index, "entity"));
        if(fighter == NULL())continue;
        if(getentityproperty(fighter, "defaultname") != "shiryu")continue;
        if(getentityproperty(fighter, "health") <= 0 || getentityproperty(fighter, "a") > 8)continue;

        float dx = getentityproperty(fighter, "x") - getentityproperty(sword, "x");
        float dz = getentityproperty(fighter, "z") - getentityproperty(sword, "z");
        if(dx < -36 || dx > 36 || dz < -18 || dz > 18)continue;
        if(!libraCubeReady())return;

        setentityvar(sword, "libra_owner", fighter);
        setentityvar(fighter, "libra_sword_equipped", 1);
        changeentityproperty(sword, "setlayer", 0);
        return;
    }
}

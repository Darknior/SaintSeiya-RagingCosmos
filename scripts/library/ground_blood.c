#ifndef RAGING_GROUND_BLOOD
#define RAGING_GROUND_BLOOD 1

void spawnRandomGroundBlood(void fighter)
{
    if(getentityvar(fighter, "ground_blood_shown")) return;

    int roll = rand()%5;
    if(roll < 0) roll = -roll;
    void model = "blood_ground_small";
    int animation = openborconstant("ANI_IDLE");
    int centerOffset = 0;
    if(roll == 1){
        model = "blood_ground_medium";
        centerOffset = 36;
    }else if(roll == 2){
        model = "blood_ground_big";
        centerOffset = 100;
    }else if(roll == 3){
        animation = openborconstant("ANI_FOLLOW1");
    }else if(roll == 4){
        animation = openborconstant("ANI_FOLLOW2");
    }

    clearspawnentry();
    setspawnentry("name", model);
    void pool = spawn();
    if(pool == NULL()) return;
    setentityvar(fighter, "ground_blood_shown", 1);

    changeentityproperty(pool, "direction", 1);
    changeentityproperty(pool, "position", getentityproperty(fighter, "x") + centerOffset,
                         getentityproperty(fighter, "z"), getentityproperty(fighter, "y"));
    if(roll >= 3) changeentityproperty(pool, "animation", animation);
    if(getentityproperty(fighter, "type") == openborconstant("TYPE_ENEMY")){
        // Keep the blood sprite palette and let its animation control opacity.
        changeentityproperty(pool, "map", 0);
    }

}

void dropRandomGroundBlood()
{
    spawnRandomGroundBlood(getlocalvar("self"));
}

#endif

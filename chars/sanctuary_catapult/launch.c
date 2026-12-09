#import "data/scripts/library/corpse_palette.c"
#import "data/scripts/library/spawn.h"

void launchCatapultRock()
{
    void crew = getlocalvar("self");
    int direction = getentityproperty(crew,"direction");
    int sign = -1;
    if(direction)sign = 1;
    float crewX = getentityproperty(crew,"x");
    float crewZ = getentityproperty(crew,"z");
    float distance = 280;
    float targetZ = crewZ;
    void target = findtarget(crew,openborconstant("ANI_ATTACK1"));
    if(target != NULL()){
        distance = (getentityproperty(target,"x") - crewX) * sign;
        targetZ = getentityproperty(target,"z");
    }
    if(distance < 160)distance = 160;
    if(distance > 440)distance = 440;

    void rock = spawn01("sanctuary_catapult_rock",131,102,0);
    if(rock == NULL())return;
    changeentityproperty(rock,"owner",crew);
    setentityvar(rock,"launch_time",openborvariant("elapsed_time"));
    setentityvar(rock,"launch_x",crewX + 131 * sign);
    setentityvar(rock,"launch_z",crewZ);
    setentityvar(rock,"impact_x",crewX + distance * sign);
    setentityvar(rock,"impact_z",targetZ);
}

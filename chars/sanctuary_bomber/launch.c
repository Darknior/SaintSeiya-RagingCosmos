#import "data/scripts/library/corpse_palette.c"
#import "data/scripts/library/spawn.h"

void launchSanctuaryBomb()
{
    void guard = getlocalvar("self");
    int sign = -1;
    if(getentityproperty(guard, "direction")) sign = 1;

    float x = getentityproperty(guard, "x");
    float z = getentityproperty(guard, "z");
    float distance = 172;
    float targetZ = z;
    void target = findtarget(guard, openborconstant("ANI_ATTACK1"));
    if(target != NULL()){
        distance = (getentityproperty(target, "x") - x) * sign;
        targetZ = getentityproperty(target, "z");
    }
    if(distance < 95) distance = 95;
    if(distance > 315) distance = 315;

    void bomb = spawn01("sanctuary_bomb", 76, 83, 0);
    if(bomb == NULL()) return;

    changeentityproperty(bomb, "owner", guard);
    setentityvar(bomb, "launch_x", x + 76 * sign);
    setentityvar(bomb, "launch_z", z);
    setentityvar(bomb, "impact_x", x + distance * sign);
    setentityvar(bomb, "impact_z", targetZ);
    setentityvar(bomb, "launch_time", openborvariant("elapsed_time"));
}

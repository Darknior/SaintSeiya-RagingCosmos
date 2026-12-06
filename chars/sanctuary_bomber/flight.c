void main()
{
    void bomb = getlocalvar("self");
    void launch = getentityvar(bomb, "launch_time");
    if(launch == NULL()) return;

    float progress = (openborvariant("elapsed_time") - launch) / 135.0;
    float targetX = getentityvar(bomb, "impact_x");
    float targetZ = getentityvar(bomb, "impact_z");
    if(progress >= 1){
        setentityvar(bomb, "launch_time", NULL());
        changeentityproperty(bomb, "position", targetX, targetZ, 0);
        performattack(bomb, openborconstant("ANI_FOLLOW1"), 0);
        return;
    }

    float startX = getentityvar(bomb, "launch_x");
    float startZ = getentityvar(bomb, "launch_z");
    float y = (83 + 232 * progress) * (1 - progress);
    changeentityproperty(bomb, "position", startX + (targetX - startX) * progress,
                         startZ + (targetZ - startZ) * progress, y);
}

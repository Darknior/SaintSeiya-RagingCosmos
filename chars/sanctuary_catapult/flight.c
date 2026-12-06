void main()
{
    void rock = getlocalvar("self");
    void launch = getentityvar(rock,"launch_time");
    if(launch == NULL())return;
    float progress = (openborvariant("elapsed_time") - launch) / 110.0;
    float targetX = getentityvar(rock,"impact_x");
    float targetZ = getentityvar(rock,"impact_z");
    if(progress >= 1){
        setentityvar(rock,"launch_time",NULL());
        changeentityproperty(rock,"position",targetX,targetZ,0);
        performattack(rock,openborconstant("ANI_FOLLOW1"),0);
        return;
    }
    float startX = getentityvar(rock,"launch_x");
    float startZ = getentityvar(rock,"launch_z");
    float altitude = (109 + 290 * progress) * (1 - progress);
    changeentityproperty(rock,"position",startX + (targetX - startX) * progress,
                         startZ + (targetZ - startZ) * progress,altitude);
}

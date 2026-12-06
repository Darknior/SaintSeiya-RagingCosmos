void main()
{
    void bomber = getlocalvar("self");
    int animation = getentityproperty(bomber, "animationID");
    if(animation != openborconstant("ANI_FALL") && animation != openborconstant("ANI_DIE")) return;
    if(getentityproperty(bomber, "animpos") != 1) return;

    int direction = 1;
    if(!getentityproperty(bomber, "direction")) direction = -1;
    int x = getentityproperty(bomber, "x") - openborvariant("xpos") + 4 * direction;
    int z = getentityproperty(bomber, "z");
    int y = z - openborvariant("ypos") - getentityproperty(bomber, "base");
    int color = rgbcolor(19, 12, 8);

    drawbox(x - 43, y - 5, 86, 2, z - 2, color, 6);
    drawbox(x - 58, y - 3, 116, 5, z - 2, color, 6);
    drawbox(x - 47, y + 2, 94, 3, z - 2, color, 6);
}

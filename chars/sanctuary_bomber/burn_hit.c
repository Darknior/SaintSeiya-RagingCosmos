void main()
{
    void target = getlocalvar("damagetaker");
    if(!target || getlocalvar("blocked")) return;
    setentityvar(target, "bomb_burn_until", openborvariant("elapsed_time") + 400);
}

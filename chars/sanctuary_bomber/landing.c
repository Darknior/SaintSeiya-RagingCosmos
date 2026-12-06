void main()
{
    void bomber = getlocalvar("self");
    int animation = getentityproperty(bomber, "animationID");
    if(animation != openborconstant("ANI_FALL") && animation != openborconstant("ANI_DIE")) return;
    if(getentityproperty(bomber, "animpos") != 0) return;

    // Keep the tumbling sprite through every bounce, right up to rest.
    if(getentityproperty(bomber, "aiflag", "falling") ||
       getentityproperty(bomber, "tossv") != 0 ||
       getentityproperty(bomber, "y") > getentityproperty(bomber, "base")) return;

    updateframe(bomber, 1);
}

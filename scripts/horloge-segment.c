void spawnClockWindowTint(void self)
{
    clearspawnentry();
    setspawnentry("name", "horloge-fond");
    void background = spawn();
    if(background == NULL()) return;

    changeentityproperty(background, "parent", self);
    changeentityproperty(background, "position", getentityproperty(self, "x"),
        getentityproperty(self, "z"), getentityproperty(self, "a"));
    changeentityproperty(background, "direction", getentityproperty(self, "direction"));
    bindentity(background, self, 0, 0, 0, 1, 0);
}

void main()
{
    void self = getlocalvar("self");
    spawnClockWindowTint(self);
    spawnClockWindowTint(self);
}

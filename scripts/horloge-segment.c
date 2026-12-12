void spawnClockWindowTint(void self, void model)
{
    clearspawnentry();
    setspawnentry("name", model);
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
    spawnClockWindowTint(self, "horloge-fond");
    spawnClockWindowTint(self, "horloge-fond");
    // Multiply the finished window color by 179/255 (about 70%).
    spawnClockWindowTint(self, "horloge-ombre");
}

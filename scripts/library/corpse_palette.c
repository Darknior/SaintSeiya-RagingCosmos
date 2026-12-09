void applyCorpsePalette(int map)
{
    void self = getlocalvar("self");
    changeentityproperty(self, "map", map);
    // Entity-level hit tints take precedence over animation draw methods.
    changedrawmethod(self, "reset", 1);
    changedrawmethod(self, "enabled", 0);
}

int tryRoadSpawnDepth(void actor, float x, float z)
{
    if(z < 235 || z > 479) return 0;
    if(checkwall(x, z - 7) || checkwall(x, z + 7)) return 0;
    changeentityproperty(actor, "z", z);
    return 1;
}

void main()
{
    void actor = getlocalvar("self");
    float x = getentityproperty(actor, "x");
    float z = getentityproperty(actor, "z");

    // Find the closest depth inside the trail, with a little room at each edge.
    int offset;
    for(offset = 0; offset <= 240; offset += 2){
        if(tryRoadSpawnDepth(actor, x, z - offset)) return;
        if(offset && tryRoadSpawnDepth(actor, x, z + offset)) return;
    }
}

#import "data/scripts/library/live_entity.c"

void revealLibraFinisher()
{
    void scene = getlocalvar("self");
    void cube = liveEntity(getentityvar(scene, "libra_coffin"));
    if(cube == NULL()) return;

    float x = getentityproperty(cube, "x") - 118;
    float z = getentityproperty(cube, "z") + 18;
    changeentityproperty(scene, "position", x, z, 0);
    changeentityproperty(scene, "direction", 1);
    setentityvar(scene, "libra_finisher_reveal", openborvariant("elapsed_time"));

    int i;
    for(i = 0; i < openborvariant("maxplayers"); i++){
        void fighter = liveEntity(getplayerproperty(i, "entity"));
        if(fighter == NULL() || getentityproperty(fighter, "dead")) continue;
        if(getentityproperty(fighter, "defaultname") != "shiryu") continue;

        changeentityproperty(fighter, "velocity", 0, 0, 0);
        setentityvar(fighter, "libra_hidden_by", scene);
        changedrawmethod(fighter, "enabled", 1);
        changedrawmethod(fighter, "scalex", 0);
        return;
    }
}

void shatterLibraCoffin()
{
    void scene = getlocalvar("self");
    void cube = liveEntity(getentityvar(scene, "libra_coffin"));
    if(cube == NULL() || getentityproperty(cube, "dead")) return;

    setentityvar(cube, "libra_finish_impact", 1);
    damageentity(cube, scene, 1, 0, openborconstant("ATK_NORMAL"));
}

void holdLibraFinisherPose()
{
    shatterLibraCoffin();
}

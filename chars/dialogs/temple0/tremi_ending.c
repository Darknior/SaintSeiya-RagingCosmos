#import "data/scripts/dialogs/animation.c"

void playTemple0Video(int scene)
{
    void path = "data/bgs/temple0/scene" + scene;
    if(getglobalvar("ui_lang") == 1)path = path + "-vf";

    // OpenBOR uses one skip setting for the entire WebM.
    playwebm(path + "-intro.webm", 1);
    playwebm(path + ".webm", 0);
}

void hideTemple0Combatant(void actor)
{
    changeentityproperty(actor, "velocity", 0, 0, 0);
    changedrawmethod(actor, "enabled", 1);
    changedrawmethod(actor, "scalex", 0);
}

void hideTemple0Combatants()
{
    int i;
    for(i = 0; i < openborvariant("ent_max"); i++){
        void actor = getentity(i);
        if(actor == NULL() || !getentityproperty(actor, "exists"))continue;
        void model = getentityproperty(actor, "defaultname");
        if(model == "athena" || model == "tremi" ||
           getentityproperty(actor, "type") == openborconstant("TYPE_PLAYER")){
            hideTemple0Combatant(actor);
        }
    }
}

void spawnTemple0Pose(void model, int x, int z, int facing)
{
    clearspawnentry();
    setspawnentry("name", model);
    void actor = spawn();
    if(actor == NULL())return;
    changeentityproperty(actor, "position", openborvariant("xpos") + x, z, 0);
    changeentityproperty(actor, "direction", facing);
}

void showTemple0Tableau()
{
    hideTemple0Combatants();
    spawnTemple0Pose("temple0_athena_fallen", 440, 432, 1);
    spawnTemple0Pose("blood_ground_medium", 650, 435, 1);
    spawnTemple0Pose("temple0_tremi_fallen", 659, 437, 1);
    spawnTemple0Pose("temple0_seiya_kneel", 355, 437, 1);
    spawnTemple0Pose("temple0_shiryu_kneel", 304, 400, 1);
    spawnTemple0Pose("temple0_hyoga_kneel", 410, 395, 1);
    spawnTemple0Pose("temple0_shun_kneel", 490, 409, 0);

    int i;
    for(i = 0; i < openborvariant("maxplayers"); i++){
        void player = getplayerproperty(i, "entity");
        if(player != NULL() && getentityproperty(player, "defaultname") == "ikki"){
            spawnTemple0Pose("temple0_ikki_kneel", 537, 443, 0);
            break;
        }
    }
}

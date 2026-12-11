#import "data/scripts/dialogs/animation.c"
#import "data/scripts/library/dialog_positions.c"

void rememberPiscesBoss()
{
    void timeline = getlocalvar("self");
    int i;
    for(i = 0; i < openborvariant("ent_max"); i++){
        void fighter = getentity(i);
        if(fighter == NULL() || !getentityproperty(fighter, "exists")) continue;
        if(getentityproperty(fighter, "defaultname") != "aphrodite") continue;

        setentityvar(timeline, "pisces_boss_x", getentityproperty(fighter, "x"));
        setentityvar(timeline, "pisces_boss_z", getentityproperty(fighter, "z"));
        setentityvar(timeline, "pisces_boss_direction", getentityproperty(fighter, "direction"));
        return;
    }
}

void spawnPiscesFinalProp(void model, float x, float z, int direction)
{
    clearspawnentry();
    setspawnentry("name", model);
    void actor = spawn();
    if(actor == NULL()) return NULL();

    changeentityproperty(actor, "position", x, z, 0);
    changeentityproperty(actor, "direction", direction);
    return actor;
}

void showPiscesAftermath()
{
    void timeline = getlocalvar("self");
    float left = openborvariant("xpos");
    float right = left + openborvariant("hresolution");
    void bossX = getentityvar(timeline, "pisces_boss_x");
    void bossZ = getentityvar(timeline, "pisces_boss_z");
    int i;

    for(i = 0; i < openborvariant("maxplayers"); i++){
        void player = getplayerproperty(i, "entity");
        if(player == NULL() || !getentityproperty(player, "exists")) continue;
        if(getentityproperty(player, "defaultname") != "shun") continue;

        float x = getentityproperty(player, "x");
        float z = getentityproperty(player, "z");
        int direction = getentityproperty(player, "direction");
        if(x < left + 62) x = left + 62;
        if(x > right - 62) x = right - 62;
        if(z < 393) z = 393;

        if(spawnPiscesFinalProp("shun_final_down", x, z, direction) != NULL()){
            void blood = spawnPiscesFinalProp("blood_ground_medium", x + 36, z + 2, 1);
            if(blood != NULL()) updateframe(blood, 2);
            setentityvar(player, "dialog_saved_z", getentityproperty(player, "z"));
            setentityvar(player, "dialog_hidden", 1);
            changeentityproperty(player, "z", -999);
        }
        break;
    }

    if(bossX != NULL() && bossZ != NULL()){
        if(bossX < left + 86) bossX = left + 86;
        if(bossX > right - 86) bossX = right - 86;
        if(bossZ < 393) bossZ = 393;
        spawnPiscesFinalProp("aphrodite_final_death", bossX, bossZ,
            getentityvar(timeline, "pisces_boss_direction"));
    }
    setentityvar(timeline, "keep_dialog_combatants", 0);
    dialogPositions(1);
}

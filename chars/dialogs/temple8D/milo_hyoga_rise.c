#import "data/scripts/dialogs/animation.c"
#import "data/scripts/library/live_entity.c"
#import "data/scripts/library/dialog_positions.c"

void endMiloHyogaRise()
{
    void player = liveEntity(getglobalvar("milo_rise_player"));
    if(player != NULL()) changeentityproperty(player, "z", getglobalvar("milo_rise_player_z"));
    void rise = liveEntity(getglobalvar("milo_rise_actor"));
    void marks = liveEntity(getglobalvar("milo_rise_blood"));
    if(rise != NULL()){
        changeentityproperty(rise, "z", -999);
        changeentityproperty(rise, "lifespancountdown", -1);
    }
    if(marks != NULL()){
        changeentityproperty(marks, "z", -999);
        changeentityproperty(marks, "lifespancountdown", -1);
    }
    void pool = liveEntity(getglobalvar("milo_rise_pool"));
    if(pool != NULL()){
        changeentityproperty(pool, "z", -999);
        changeentityproperty(pool, "lifespancountdown", -1);
    }
    setglobalvar("milo_rise_pool", NULL());
    setglobalvar("milo_rise_player", NULL());
    setglobalvar("milo_rise_player_z", NULL());
    setglobalvar("milo_rise_actor", NULL());
    setglobalvar("milo_rise_blood", NULL());
}

void spawnMiloRiseProp(void model, float x, float z, float y, int direction)
{
    clearspawnentry();
    setspawnentry("name", model);
    void prop = spawn();
    if(prop != NULL()){
        changeentityproperty(prop, "position", x, z, y);
        changeentityproperty(prop, "direction", direction);
    }
    return prop;
}

void startMiloHyogaRise(int wounds)
{
    endMiloHyogaRise();
    dialogPositions(0);
    void player = NULL();
    int slot;
    for(slot = 0; slot < openborvariant("maxplayers"); slot++){
        void fighter = liveEntity(getplayerproperty(slot, "entity"));
        if(fighter == NULL() || getentityproperty(fighter, "dead")) continue;
        if(player == NULL()) player = fighter;
        if(getentityproperty(fighter, "defaultname") == "hyoga"){
            player = fighter;
            break;
        }
    }
    if(player == NULL()) return;

    float x = getentityproperty(player, "x");
    float z = getentityproperty(player, "z");
    float y = getentityproperty(player, "base");
    int direction = getentityproperty(player, "direction");
    for(slot = 0; slot < openborvariant("ent_max"); slot++){
        void enemy = getentity(slot);
        if(enemy != NULL() && getentityproperty(enemy, "exists") &&
           getentityproperty(enemy, "defaultname") == "milo"){
            direction = getentityproperty(enemy, "x") >= x;
            break;
        }
    }

    void actor = spawnMiloRiseProp("hyoga_milo_rise", x, z, y, direction);
    if(actor == NULL()) return;
    setglobalvar("milo_rise_actor", actor);
    setglobalvar("milo_rise_player", player);
    setglobalvar("milo_rise_player_z", z);
    changeentityproperty(player, "z", -999);

    void blood = spawnMiloRiseProp("hyoga_milo_blood", x, z + 1, y + 1, direction);
    if(blood != NULL() && wounds == 1){
        changeentityproperty(blood, "animation", openborconstant("ANI_FOLLOW1"));
    }
    setglobalvar("milo_rise_blood", blood);

    void poolModel = "blood_ground_small";
    int poolX = 0;
    if(wounds > 1){
        poolModel = "blood_ground_big";
        poolX = 100;
    }
    void pool = spawnMiloRiseProp(poolModel, x + poolX, z, y, 1);
    setglobalvar("milo_rise_pool", pool);
    if(pool != NULL()) updateframe(pool, 2);
}

void setMiloHyogaRiseFrame(int frame)
{
    void actor = liveEntity(getglobalvar("milo_rise_actor"));
    void blood = liveEntity(getglobalvar("milo_rise_blood"));
    if(actor != NULL()) updateframe(actor, frame);
    if(blood != NULL()) updateframe(blood, frame);
}

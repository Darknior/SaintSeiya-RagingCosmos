#import "data/scripts/library/live_entity.c"
#import "data/scripts/library/safe_expire.c"

void showTemple6SceneActor(void key, void model, int frame, float x, float z)
{
    void actor = liveEntity(getlocalvar(key));
    if(actor == NULL()){
        clearspawnentry();
        setspawnentry("name", model);
        actor = spawn();
        if(actor == NULL()) return;

        changeentityproperty(actor, "direction", 1);
        changeentityproperty(actor, "position", x, z, 0);
        setlocalvar(key, actor);
    }
    if(getentityproperty(actor, "animpos") != frame) updateframe(actor, frame);
}

void hideTemple6SceneActor(void key)
{
    void handle = getlocalvar(key);
    if(handle == NULL()) return;
    void actor = liveEntity(handle);
    if(actor != NULL()){
        changeentityproperty(actor, "z", -999);
        expireEntity(actor);
    }
    setlocalvar(key, NULL());
}

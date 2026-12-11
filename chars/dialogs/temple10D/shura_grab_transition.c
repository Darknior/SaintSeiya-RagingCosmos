#import "data/scripts/dialogs/animation.c"

void findShuraGrabActor()
{
    int i;
    for(i = 0; i < openborvariant("ent_max"); i++){
        void actor = getentity(i);
        if(actor == NULL() || !getentityproperty(actor, "exists")) continue;
        if(getentityproperty(actor, "defaultname") == "shiryu_shura_grab") return actor;
    }
    return NULL();
}

void showShuraGrabActor()
{
    if(findShuraGrabActor() != NULL()) return;

    clearspawnentry();
    setspawnentry("name", "shiryu_shura_grab");
    void actor = spawn();
    if(actor == NULL()) return;

    changeentityproperty(actor, "position", openborvariant("xpos") + 459, 423, 0);
    changeentityproperty(actor, "direction", 1);
}

void hideShuraGrabActor()
{
    void actor = findShuraGrabActor();
    if(actor != NULL()) changeentityproperty(actor, "lifespancountdown", -1);
}

void playShuraVideo(int scene, int noSkip)
{
    void suffix = "-vostfr.webm";
    if(getglobalvar("ui_lang") == 1) suffix = "-vf.webm";
    playwebm("data/bgs/temple10D-boss/scene" + scene + suffix, noSkip);
}

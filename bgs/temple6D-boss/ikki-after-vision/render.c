#import "data/bgs/temple6D-boss/scene-actor.c"

#import "data/scripts/library/live_entity.c"

void drawIkkiAfterVision(int active, int keepHidden)
{
    void start = getlocalvar("ikki_vision_start");
    if(!active){
        hideTemple6SceneActor("temple6_ikki");
        if(start != NULL() && !keepHidden){
            void player = liveEntity(getlocalvar("ikki_vision_player"));
            if(player != NULL()){
                float z = getlocalvar("ikki_vision_z");
                if(getentityvar(player, "dialog_hidden") == 1){
                    setentityvar(player, "dialog_saved_z", z);
                }else{
                    changeentityproperty(player, "z", z);
                }
            }
            setlocalvar("ikki_vision_player", NULL());
            setlocalvar("ikki_vision_start", NULL());
        }
        return;
    }

    int now = openborvariant("elapsed_time");
    if(start == NULL()){
        float x = openborvariant("xpos") + 240;
        float z = 402;
        int i;
        for(i = 0; i < openborvariant("maxplayers"); i++){
            void player = getplayerproperty(i, "entity");
            if(player == NULL() || !getentityproperty(player, "exists")) continue;
            if(getentityproperty(player, "defaultname") != "ikki") continue;
            z = getentityproperty(player, "z");
            x = getentityproperty(player, "x");
            setlocalvar("ikki_vision_player", player);
            changeentityproperty(player, "z", -999);
            break;
        }
        setlocalvar("ikki_vision_x", x);
        setlocalvar("ikki_vision_z", z);
        setlocalvar("ikki_vision_start", now);
        int volume = openborvariant("effectvol");
        playsample(openborvariant("global_sample_fall"), 0, volume, volume, 100, 0);
        start = now;
    }

    float seconds = (now - start) * 1.0 / openborvariant("game_speed");
    int frame = 2;
    if(seconds >= 0.30) frame = 3 + trunc((seconds - 0.30) * 6.25);
    if(frame > 6) frame = 2;

    showTemple6SceneActor("temple6_ikki", "temple6_scene_actor", frame - 2,
        getlocalvar("ikki_vision_x"), getlocalvar("ikki_vision_z"));
}

void freeIkkiAfterVision()
{
    drawIkkiAfterVision(0, 0);
}

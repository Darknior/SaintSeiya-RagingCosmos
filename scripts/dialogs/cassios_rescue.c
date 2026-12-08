#import "data/scripts/library/live_entity.c"
#import "data/scripts/library/safe_expire.c"
#import "data/scripts/library/dialog_players.c"

void main()
{
    if(openborvariant("game_paused")) return;

    void cassios = getlocalvar("self");
    void boss = liveEntity(getentityproperty(cassios, "parent"));
    if(boss == NULL()){
        expireEntity(cassios);
        return;
    }

    int anim = getentityproperty(cassios, "animationID");
    if(anim == openborconstant("ANI_IDLE")){
        float start = getentityvar(cassios, "rescue_start_x");
        float end = getentityvar(cassios, "rescue_end_x");
        int elapsed = openborvariant("elapsed_time") - getentityvar(cassios, "rescue_start_tick");
        float seconds = elapsed * 1.0 / openborvariant("game_speed");
        float x = start + seconds * (620.0 / 3.0);
        float z = getentityproperty(boss, "z");
        if(x < end){
            changeentityproperty(cassios, "position", x, z, 0);
            int frame = trunc(seconds * 11) % 8;
            if(getentityproperty(cassios, "animpos") != frame) updateframe(cassios, frame);
            return;
        }

        changeentityproperty(cassios, "position", end, z, 0);
        changeentityproperty(cassios, "animation", openborconstant("ANI_GRAB"));
        changeentityproperty(boss, "direction", 0);
        bindentity(boss, cassios, 72, 1, 24, 0);
        updateframe(boss, 10); // Aiolia's held pose in the death timeline.
        return;
    }

    if(anim == openborconstant("ANI_GRAB") && getglobalvar("cassios_rescue") == "fall"){
        setglobalvar("cassios_rescue", NULL());
        float left = openborvariant("xpos");
        bindentity(boss, NULL());
        changeentityproperty(cassios, "position", left + 160, NULL(), 0);
        changeentityproperty(cassios, "animation", openborconstant("ANI_FOLLOW2"));
        changeentityproperty(boss, "position", left + 320, NULL(), 0);
        changeentityproperty(boss, "direction", 0);
        updateframe(boss, 11); // Standing after Cassios falls.
        placeSeiyaFacingAiolia(boss);
        spawnRescuePool(cassios, "blood_ground_big", 84);
    }

    if(getglobalvar("aiolia") == "fall"){
        setglobalvar("aiolia", NULL());
        updateframe(boss, 12);
        spawnRescuePool(boss, "blood_ground_medium", 84);
    }

    int now = openborvariant("elapsed_time");
    if(getglobalvar("aiolia") == "rise"){
        setglobalvar("aiolia", NULL());
        setentityvar(cassios, "aiolia_rise_tick", now);
    }

    void riseTick = getentityvar(cassios, "aiolia_rise_tick");
    if(riseTick != NULL()){
        int step = trunc((now - riseTick) * 10.0 / openborvariant("game_speed"));
        if(step >= 3){
            step = 3;
            setentityvar(cassios, "aiolia_rise_tick", NULL());
        }
        int frame = 13 + step; // Four rise poses in Aiolia's death timeline.
        if(getentityproperty(boss, "animpos") != frame) updateframe(boss, frame);
    }
}

void placeSeiyaFacingAiolia(void boss)
{
    float x = getentityproperty(boss, "x") + 180;
    float z = getentityproperty(boss, "z");
    int i;
    for(i = 0; i < openborvariant("maxplayers"); i++){
        void seiya = getplayerproperty(i, "entity");
        if(seiya == NULL() || !getentityproperty(seiya, "exists")) continue;
        if(getentityproperty(seiya, "defaultname") != "seiya" || getentityproperty(seiya, "dead")) continue;

        changeentityproperty(seiya, "position", x, z, 0);
        changeentityproperty(seiya, "base", 0);
        changeentityproperty(seiya, "direction", 0);
        idleDialoguePlayer(seiya);
        return;
    }
}

void spawnRescuePool(void actor, void model, int centerOffset)
{
    clearspawnentry();
    setspawnentry("name", model);
    void pool = spawn();
    if(pool == NULL()) return;

    changeentityproperty(pool, "direction", 1);
    changeentityproperty(pool, "position",
        getentityproperty(actor, "x") + centerOffset, getentityproperty(actor, "z"), 0);

    // Select the settled pool immediately while the dialogue freezes animations.
    updateframe(pool, 2);
}

void advanceTemple4Decoration(void actor, int now, int dialogue, int loopStart, int loopEnd, int rises)
{
    void due = getentityvar(actor, "temple4_dialog_frame_due");
    if(!dialogue){
        if(due != NULL()){
            // OpenBOR resumes only on an exact nextanim tick.
            if(due <= now)due = now + 1;
            changeentityproperty(actor, "nextanim", due);
            setentityvar(actor, "temple4_dialog_frame_due", NULL());
        }
        return;
    }

    if(due == NULL())due = getentityproperty(actor, "nextanim");
    if(now >= due){
        int frame = getentityproperty(actor, "animpos") + 1;
        if(frame == loopEnd){
            if(loopStart < 0)return;
            frame = loopStart;
        }
        float oldBase = getentityproperty(actor, "base");
        updateframe(actor, frame);
        if(rises){
            float lift = getentityproperty(actor, "base") - oldBase;
            changeentityproperty(actor, "a", getentityproperty(actor, "a") + lift);
        }
        due = getentityproperty(actor, "nextanim");
    }
    setentityvar(actor, "temple4_dialog_frame_due", due);
}

int temple4FogDrift(int travel, int period, int distance)
{
    int phase = travel % period;
    int half = period / 2;
    if(phase > half)phase = period - phase;
    return phase * distance / half;
}

void moveTemple4Fog(int dialogue, int now)
{
    void last = getlocalvar("temple4_fog_tick");
    if(!dialogue || last == NULL() || last > now){
        if(dialogue)setlocalvar("temple4_fog_tick", now);
        else setlocalvar("temple4_fog_tick", NULL());
        return;
    }
    if(now == last)return;
    setlocalvar("temple4_fog_tick", now);

    void oldTravel = getlocalvar("temple4_fog_travel");
    if(oldTravel == NULL())oldTravel = 0;
    int newTravel = oldTravel + now - last;
    int speed = openborvariant("game_speed");
    int layer;
    for(layer = 0; layer < 3; layer++){
        int period = speed * (8 + 2 * layer);
        int distance = 64 - 8 * layer;
        if(layer != 1)distance = -distance;
        int offset = temple4FogDrift(newTravel, period, distance) -
                     temple4FogDrift(oldTravel, period, distance);
        int lift = temple4FogDrift(newTravel, period, 5) -
                   temple4FogDrift(oldTravel, period, 5);
        if(offset)changelayerproperty("fglayer", layer, "xoffset",
                         getlayerproperty("fglayer", layer, "xoffset") + offset);
        if(lift)changelayerproperty("fglayer", layer, "zoffset",
                         getlayerproperty("fglayer", layer, "zoffset") + lift);
    }
    setlocalvar("temple4_fog_travel", newTravel);
}

void temple4bShiryuDamage(int restore)
{
    int slot;
    for(slot = 0; slot < openborvariant("maxplayers"); slot++){
        void fighter = getplayerproperty(slot, "entity");
        if(fighter == NULL() || !getentityproperty(fighter, "exists") ||
           getentityproperty(fighter, "defaultname") != "shiryu")continue;

        int saved = getentityvar(fighter, "temple4b_damage_saved") == 1;
        if(saved != restore)continue;
        int attack;
        for(attack = 0; attack < openborvariant("maxattacktypes"); attack++){
            void key = "temple4b_offense_" + attack;
            if(restore){
                changeentityproperty(fighter, "offense", attack, getentityvar(fighter, key));
                setentityvar(fighter, key, NULL());
            }else{
                setentityvar(fighter, key, getentityproperty(fighter, "offense", attack));
                changeentityproperty(fighter, "offense", attack, 6);
            }
        }
        setentityvar(fighter, "temple4b_damage_saved", 1 - restore);
    }
}

void main()
{
    if(openborvariant("game_paused"))return;
    setglobalvar("temple4b_active", 1);
    temple4bShiryuDamage(0);
    int dialogue = openborvariant("textbox") != NULL();
    if(!dialogue && !getlocalvar("temple4_dialogue_active"))return;
    setlocalvar("temple4_dialogue_active", dialogue);

    int now = openborvariant("elapsed_time");
    moveTemple4Fog(dialogue, now);
    int phase = getglobalvar("temple4b_final_phase");
    int i;
    for(i = 0; i < openborvariant("ent_max"); i++){
        void actor = getentity(i);
        if(actor == NULL() || !getentityproperty(actor, "exists"))continue;
        void name = getentityproperty(actor, "defaultname");
        if(name == "temple4_heads" || name == "temple4_wallheads"){
            advanceTemple4Decoration(actor, now, dialogue, 10, 38, 0);
        }else if(name == "temple4_faces01"){
            advanceTemple4Decoration(actor, now, dialogue, 4, 5, 1);
        }else if(name == "temple4_faces02" || name == "temple4_faces03"){
            advanceTemple4Decoration(actor, now, dialogue, 4, 6, 1);
        }else if(phase == 1 && name == "deathmask"){
            advanceTemple4Decoration(actor, now, dialogue, 0, 6, 0);
        }else if(phase == 2){
            if(name == "deathmask")advanceTemple4Decoration(actor, now, dialogue, -1, 28, 0);
            if(name == "deathmask_circles")advanceTemple4Decoration(actor, now, dialogue, -1, 67, 0);
            if(name == "deathmask_constellation")advanceTemple4Decoration(actor, now, dialogue, -1, 20, 0);
            if(name == "deathmask_thunder")advanceTemple4Decoration(actor, now, dialogue, -1, 9, 0);
            if(name == "aldebaran_aura")advanceTemple4Decoration(actor, now, dialogue, -1, 25, 0);
            if(name == "aldebaran_super_lights")advanceTemple4Decoration(actor, now, dialogue, 0, 24, 0);
        }
    }
}

void ondestroy()
{
    temple4bShiryuDamage(1);
    setglobalvar("temple4b_active", NULL());
    setglobalvar("temple4b_final_phase", NULL());
}

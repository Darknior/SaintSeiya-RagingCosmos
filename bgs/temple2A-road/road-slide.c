float roadSlideDepth(float x, float z, int direction)
{
    float nextX = x + direction * 2.0;
    if(nextX < 0 || nextX >= openborvariant("levelwidth"))return z;
    if(!checkwall(nextX,z))return z;

    // Look for a free diagonal beside the current position. Leave X to the
    // normal movement code so enemies, camera boundaries and waits still apply.
    float step;
    for(step = 0.5; step <= 2.5; step += 0.5){
        if(z-step >= openborvariant("PLAYER_MIN_Z") && !checkwall(x,z-step) && !checkwall(nextX,z-step))return z-step;
        if(z+step <= openborvariant("PLAYER_MAX_Z") && !checkwall(x,z+step) && !checkwall(nextX,z+step))return z+step;
    }
    return z;
}

void slidePlayersAlongRoad()
{
    if(openborvariant("game_paused") || openborvariant("textbox"))return;

    int now = openborvariant("elapsed_time");
    int player;
    for(player=0; player<openborvariant("maxplayers"); player++){
        int left = playerkeys(player,0,"moveleft") != 0;
        int right = playerkeys(player,0,"moveright") != 0;
        if(left == right)continue;

        void fighter = getplayerproperty(player,"entity");
        if(typeof(fighter) != openborconstant("VT_PTR") || fighter == NULL())continue;
        if(getentityproperty(fighter,"dead") || getentityproperty(fighter,"a") > 0)continue;
        int anim = getentityproperty(fighter,"animationid");
        if(anim != openborconstant("ANI_IDLE") && anim != openborconstant("ANI_WALK") &&
           anim != openborconstant("ANI_RUN") && anim != openborconstant("ANI_BACKWALK"))continue;
        if(getentityvar(fighter,"road_slide_tick") == now)continue;

        float x = getentityproperty(fighter,"x");
        float z = getentityproperty(fighter,"z");
        float nextZ = roadSlideDepth(x,z,right-left);
        if(nextZ<z && playerkeys(player,0,"movedown"))continue;
        if(nextZ>z && playerkeys(player,0,"moveup"))continue;
        if(nextZ != z){
            setentityvar(fighter,"road_slide_tick",now);
            changeentityproperty(fighter,"z",nextZ);
        }
    }
}

void slideRoadEnemy(void enemy)
{
    if(getentityproperty(enemy,"dead") || getentityproperty(enemy,"a") > 0) return;
    if(getentityproperty(enemy,"attacking"))return;
    int anim = getentityproperty(enemy,"animationid");
    if(anim != openborconstant("ANI_IDLE") && anim != openborconstant("ANI_WALK") &&
       anim != openborconstant("ANI_RUN") && anim != openborconstant("ANI_BACKWALK"))return;

    int now = openborvariant("elapsed_time");
    if(getentityvar(enemy,"road_slide_tick") == now)return;
    float x = getentityproperty(enemy,"x");
    float z = getentityproperty(enemy,"z");
    float motion = getentityproperty(enemy,"xdir");
    int direction = 0;
    if(motion > 0)direction=1;
    if(motion < 0)direction=-1;

    // At some edges OpenBOR zeros the horizontal velocity before this update.
    // Use the enemy's own target to recover the intended side when pursuing.
    if(direction == 0){
        void target = findtarget(enemy);
        if(typeof(target) != openborconstant("VT_PTR") || target == NULL())return;
        if(getentityproperty(target,"type") != openborconstant("TYPE_PLAYER"))return;
        float distance = getentityproperty(target,"x") - x;
        if(distance > 55)direction=1;
        if(distance < -55)direction=-1;
    }
    if(direction == 0)return;

    float nextZ = roadSlideDepth(x,z,direction);
    if(nextZ != z){
        setentityvar(enemy,"road_slide_tick",now);
        changeentityproperty(enemy,"z",nextZ);
    }
}

void slideEnemiesAlongRoad()
{
    if(openborvariant("game_paused") || openborvariant("textbox"))return;

    int index;
    for(index=0; index<openborvariant("ent_max"); index++){
        void enemy = getentity(index);
        if(typeof(enemy) != openborconstant("VT_PTR") || enemy == NULL())continue;
        if(!getentityproperty(enemy,"exists") || getentityproperty(enemy,"type") != openborconstant("TYPE_ENEMY"))continue;
        slideRoadEnemy(enemy);
    }
}

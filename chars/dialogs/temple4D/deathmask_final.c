#import "data/scripts/dialogs/animation.c"
#import "data/scripts/library/live_entity.c"

void holdDeathmaskIdle()
{
    if(getglobalvar("temple4b_active") != 1)return;

    int i;
    for(i = 0; i < openborvariant("ent_max"); i++){
        void boss = getentity(i);
        if(boss == NULL() || !getentityproperty(boss, "exists"))continue;
        if(getentityproperty(boss, "defaultname") != "deathmask" ||
           getentityproperty(boss, "animationID") != openborconstant("ANI_DIE"))continue;
        setentityvar(getlocalvar("self"), "temple4b_finisher", boss);
        changeentityproperty(boss, "animation", openborconstant("ANI_IDLE"));
        setglobalvar("temple4b_final_phase", 1);
        return;
    }
}

void startDeathmaskFinalAttack()
{
    if(getglobalvar("temple4b_active") != 1)return;
    void dialogue = getlocalvar("self");
    void boss = liveEntity(getentityvar(dialogue, "temple4b_finisher"));
    if(boss == NULL())return;

    int now = openborvariant("elapsed_time");
    int speed = openborvariant("game_speed");
    setentityvar(boss, "temple4_dialog_frame_due", NULL());
    changeentityproperty(boss, "animation", openborconstant("ANI_FREESPECIAL6"));
    setglobalvar("temple4b_final_phase", 2);
    // The animation's 28 frames run for 375 centiseconds.
    changeentityproperty(dialogue, "nextanim", now + speed * 4);
}

void playDeathmaskEnding()
{
    int midboss = getglobalvar("temple4b_active") == 1;
    void folder = "data/bgs/temple4D-boss/";
    if(midboss)folder = "data/bgs/temple4B-midboss/";
    playwebm(folder + "scene1.webm", 1);
    playwebm(folder + "scene2.webm", 0);
    if(midboss){
        changeentityproperty(getlocalvar("self"), "nextanim", openborvariant("elapsed_time") + 1);
    }
}

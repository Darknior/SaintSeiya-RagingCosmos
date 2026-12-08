#import "data/scripts/dialogs/animation.c"

void startCassiosRescue()
{
    void dialogue = getlocalvar("self");
    if(getentityvar(dialogue, "cassios_started")) return;

    int i;
    for(i = 0; i < openborvariant("ent_max"); i++){
        void boss = getentity(i);
        if(boss == NULL() || !getentityproperty(boss, "exists")) continue;
        if(getentityproperty(boss, "defaultname") != "aiolia" ||
           getentityproperty(boss, "animationID") != openborconstant("ANI_DIE")) continue;

        clearspawnentry();
        setspawnentry("name", "cassios_rescue");
        void cassios = spawn();
        if(cassios == NULL()) return;

        float left = openborvariant("xpos");
        float bossX = getentityproperty(boss, "x");
        float bossZ = getentityproperty(boss, "z");
        if(bossX < left + 150){
            bossX = left + 150;
            changeentityproperty(boss, "position", bossX, bossZ, 0);
        }

        changeentityproperty(cassios, "parent", boss);
        changeentityproperty(cassios, "direction", 1);
        changeentityproperty(cassios, "position", left - 65, bossZ, 0);
        setentityvar(cassios, "rescue_start_x", left - 65);
        setentityvar(cassios, "rescue_end_x", bossX - 72);
        setentityvar(cassios, "rescue_start_tick", openborvariant("elapsed_time"));
        setentityvar(dialogue, "cassios_started", 1);
        setglobalvar("cassios_rescue", NULL());
        setglobalvar("aiolia", NULL());
        return;
    }
}

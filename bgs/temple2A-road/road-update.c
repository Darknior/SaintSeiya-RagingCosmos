#import "data/bgs/temple2A-road/road-slide.c"
void startSeiyaRoadDialogue()
{
    if(getlocalvar("seiya_road_intro_shown"))return;

    int slot;
    for(slot = 0; slot < openborvariant("maxplayers"); slot++){
        void fighter = getplayerproperty(slot, "entity");
        if(fighter == NULL() || getentityproperty(fighter, "dead"))continue;
        if(getentityproperty(fighter, "defaultname") != "seiya")continue;
        if(getentityproperty(fighter, "x") < 500)continue;

        clearspawnentry();
        setspawnentry("name", "temple2A-seiya-intro");
        void dialogue = spawn();
        if(dialogue == NULL())return;
        changeentityproperty(dialogue, "position", getentityproperty(fighter, "x"),
                             getentityproperty(fighter, "z"), 0);
        setlocalvar("seiya_road_intro_shown", 1);
        return;
    }
}

void main()
{
    slidePlayersAlongRoad();
    slideEnemiesAlongRoad();
    startSeiyaRoadDialogue();
}

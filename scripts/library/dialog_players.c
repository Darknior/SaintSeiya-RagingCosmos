#ifndef RAGING_DIALOG_PLAYERS
#define RAGING_DIALOG_PLAYERS 1

void idleDialoguePlayer(void player)
{
    float ground = getentityproperty(player, "base");
    changeentityproperty(player, "position", NULL(), NULL(), ground);
    changeentityproperty(player, "velocity", 0, 0, 0);
    changeentityproperty(player, "takeaction", NULL());
    changeentityproperty(player, "aiflag", "jumping", 0);
    changeentityproperty(player, "aiflag", "drop", 0);
    changeentityproperty(player, "aiflag", "attacking", 0);
    changeentityproperty(player, "aiflag", "inpain", 0);
    changeentityproperty(player, "aiflag", "blocking", 0);
    changeentityproperty(player, "aiflag", "charging", 0);
    changeentityproperty(player, "animation", openborconstant("ANI_IDLE"));
    changeentityproperty(player, "aiflag", "idling", 1);
}

void faceDialogueBoss(void player)
{
    float playerX = getentityproperty(player, "x");
    float closest = -1;
    float offset = 0;
    int i;
    for(i = 0; i < openborvariant("ent_max"); i++){
        void boss = getentity(i);
        if(boss == NULL() || !getentityproperty(boss, "exists") || !getentityproperty(boss, "boss")) continue;
        if(getentityproperty(boss, "defaultname") == "dialog_wait") continue;

        float dx = getentityproperty(boss, "x") - playerX;
        float distance = dx * dx;
        if(closest < 0 || distance < closest){
            closest = distance;
            offset = dx;
        }
    }

    if(offset > 0) changeentityproperty(player, "direction", 1);
    if(offset < 0) changeentityproperty(player, "direction", 0);
}

void idlePlayersAtDialogueStart(void dialogue)
{
    if(!openborvariant("in_level") || openborvariant("game_paused") || !dialogue) return;
    if(getentityvar(dialogue, "dialog_players_idled")) return;
    setentityvar(dialogue, "dialog_players_idled", 1);

    int i;
    for(i = 0; i < openborvariant("maxplayers"); i++){
        void player = getplayerproperty(i, "entity");
        if(player == NULL() || !getentityproperty(player, "exists") || getentityproperty(player, "dead")) continue;
        idleDialoguePlayer(player);
        faceDialogueBoss(player);
    }
}

#endif

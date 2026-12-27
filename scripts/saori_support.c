#import "data/scripts/library/ground_pebbles.c"

void drawTemple0OpeningFlare()
{
    int now = openborvariant("elapsed_time");
    int speed = openborvariant("game_speed");
    float seconds = now * 1.0 / speed;
    if(seconds <= 1.35 || seconds >= 6.4)return;

    float fade = (seconds-1.35)/2.25;
    if(seconds >= 3.6)fade = (6.4-seconds)/2.8;
    fade = fade*fade*(3.0-2.0*fade);

    void flare = getlocalvar("temple0_opening_flare");
    if(flare == NULL()){
        flare = loadsprite("data/bgs/temple2A-road/sunlights.png");
        if(flare == NULL())return;
        setlocalvar("temple0_opening_flare", flare);
    }

    int light = trunc(fade*152);
    int cameraX = trunc(openborvariant("xpos")*0.18);
    changedrawmethod(NULL(), "reset", 1);
    changedrawmethod(NULL(), "enabled", 1);
    changedrawmethod(NULL(), "alpha", 1);
    changedrawmethod(NULL(), "scalex", 280);
    changedrawmethod(NULL(), "scaley", 280);
    changedrawmethod(NULL(), "channelr", light);
    changedrawmethod(NULL(), "channelg", light);
    changedrawmethod(NULL(), "channelb", light);
    drawsprite(flare, openborvariant("hresolution")-875-cameraX, -42,
               openborvariant("PLAYER_MAX_Z")+1500);
    changedrawmethod(NULL(), "reset", 1);
}

// Saori rallies injured fighters who return to her during the prologue.
void main()
{
    if(!openborvariant("in_level") || openborvariant("game_paused"))return;
    int top = openborvariant("PLAYER_MIN_Z") + 4;
    int bottom = openborvariant("PLAYER_MAX_Z") - 8;
    drawGroundScatter(openborvariant("elapsed_time"), top, bottom, 60,
                      "data/bgs/temple0/ground-pebbles", rgbcolor(79, 45, 59),
                      "pebble-", 0.65, 1);

    drawTemple0OpeningFlare();

    if(getglobalvar("line1") || getglobalvar("lockButton")==1)return;

    int player;
    for(player=0;player<openborvariant("maxplayers");player++){
        if(getlocalvar("saori_helped_"+player))continue;
        void hero=getplayerproperty(player,"entity");
        if(hero==NULL())continue;
        int current=getentityproperty(hero,"health");
        int maximum=getentityproperty(hero,"maxhealth");
        if(current<=0 || current*2>maximum)continue;

        void saori=NULL();
        int i;
        for(i=0;i<openborvariant("ent_max");i++){
            void actor=getentity(i);
            if(actor==NULL() || !getentityproperty(actor,"exists"))continue;
            if(getentityproperty(actor,"defaultname")=="athena" && getentityproperty(actor,"health")>0){
                saori=actor;
                break;
            }
        }
        if(saori==NULL())return;
        float dx=getentityproperty(hero,"x")-getentityproperty(saori,"x");
        float dz=getentityproperty(hero,"z")-getentityproperty(saori,"z");
        if(dx<-85 || dx>85 || dz<-40 || dz>40)continue;
        changeentityproperty(hero,"health",current+maximum/5);
        setlocalvar("saori_helped_"+player,1);
    }
}

void ondestroy()
{
    freeGroundPebbles();
    void flare = getlocalvar("temple0_opening_flare");
    if(flare != NULL())free(flare);
    setlocalvar("temple0_opening_flare", NULL());
}

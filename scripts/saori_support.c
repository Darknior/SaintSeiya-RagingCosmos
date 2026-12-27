#import "data/bgs/temple2A-road/fauna/render.c"
#import "data/scripts/library/aries_birds.c"
#import "data/scripts/library/ground_pebbles.c"

void drawTemple0OpeningFlare()
{
    int now = openborvariant("elapsed_time");
    int speed = openborvariant("game_speed");
    float seconds = now * 1.0 / speed;
    // Hold through the stage fade-in, then ease the light down to zero.
    if(seconds >= 9.0)return;
    float fade = 1.0;
    if(seconds > 3.5)fade = (9.0-seconds)/5.5;
    fade = fade*fade*(3.0-2.0*fade);

    void flare = getlocalvar("temple0_opening_flare");
    if(flare == NULL()){
        flare = loadsprite("data/bgs/temple2A-road/sunlights.png");
        if(flare == NULL())return;
        setlocalvar("temple0_opening_flare", flare);
    }

    int light = trunc(fade*255);
    if(light <= 0)return;
    changedrawmethod(NULL(), "reset", 1);
    changedrawmethod(NULL(), "enabled", 1);
    changedrawmethod(NULL(), "alpha", 1);
    changedrawmethod(NULL(), "scalex", 280);
    changedrawmethod(NULL(), "scaley", 280);
    changedrawmethod(NULL(), "tintmode", 2);
    changedrawmethod(NULL(), "tintcolor", rgbcolor(light, light, light));
    drawsprite(flare, openborvariant("hresolution")-875, -42,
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

    drawAriesBirds(0);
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
    freeRoadFaunaKind("bird");
    freeGroundPebbles();
    void flare = getlocalvar("temple0_opening_flare");
    if(flare != NULL())free(flare);
    setlocalvar("temple0_opening_flare", NULL());
}

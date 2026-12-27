#import "data/bgs/temple2A-road/fauna/render.c"
#import "data/scripts/library/aries_birds.c"
#import "data/scripts/library/ground_pebbles.c"
#import "data/bgs/temple1/grass/render.c"

void drawAriesOpeningFlare()
{
    int now = openborvariant("elapsed_time");
    int speed = openborvariant("game_speed");
    float seconds = now * 1.0 / speed;
    // Hold through the stage fade-in, then ease the light down to zero.
    if(seconds >= 9.0)return;
    float fade = 1.0;
    if(seconds > 3.5)fade = (9.0-seconds)/5.5;
    fade = fade*fade*(3.0-2.0*fade);

    void flare = getlocalvar("aries_opening_flare");
    if(flare == NULL()){
        flare = loadsprite("data/bgs/temple2A-road/sunlights.png");
        if(flare == NULL())return;
        setlocalvar("aries_opening_flare", flare);
    }

    int light = trunc(fade*255);
    if(light <= 0)return;
    int cameraX = trunc(openborvariant("xpos")*0.1);
    changedrawmethod(NULL(), "reset", 1);
    changedrawmethod(NULL(), "enabled", 1);
    changedrawmethod(NULL(), "alpha", 1);
    changedrawmethod(NULL(), "scalex", 312);
    changedrawmethod(NULL(), "scaley", 312);
    changedrawmethod(NULL(), "tintmode", 2);
    changedrawmethod(NULL(), "tintcolor", rgbcolor(light, light, light));
    drawsprite(flare, -14-cameraX, -74,
               openborvariant("PLAYER_MAX_Z")+1500);
    changedrawmethod(NULL(), "reset", 1);
}

void main()
{
    if(openborvariant("game_paused")) return;

    drawAriesGrass();
    drawAriesBirds(210);
    drawAriesOpeningFlare();

    int top = openborvariant("PLAYER_MIN_Z") + 2;
    int bottom = openborvariant("PLAYER_MAX_Z") - 11;
    drawGroundPebbles(openborvariant("elapsed_time"), top, bottom, 60, "data/bgs/temple1/ground-pebbles", rgbcolor(35, 49, 82));
}

void ondestroy()
{
    freeRoadFaunaKind("bird");
    freeGroundPebbles();
    freeAriesGrass();
    void flare = getlocalvar("aries_opening_flare");
    if(flare != NULL())free(flare);
    setlocalvar("aries_opening_flare", NULL());
}

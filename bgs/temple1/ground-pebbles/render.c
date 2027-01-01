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

// Multiply the cloud texture into a white silhouette of the cliffs, temple, paving and actors.
// Zero outside it stays transparent, including the distant hills and sky.
void drawAriesCloudShade()
{
    if(getglobalvar("special_covers_scenery"))return;
    void shade=getlocalvar("ariesShade");
    if(shade==NULL()){
        shade=loadsprite("data/bgs/temple1/ground-pebbles/aries-cloud-banks.png");
        if(shade==NULL())return;
        setlocalvar("ariesShade",shade);
    }
    void canvas=getlocalvar("ariesShadeCanvas");
    if(canvas==NULL()){
        canvas=allocscreen(864,486);
        if(canvas==NULL())return;
        setlocalvar("ariesShadeCanvas",canvas);
    }
    int cx=trunc(openborvariant("xpos"))-openborvariant("gfx_x_offset");
    int cy=trunc(openborvariant("ypos"))-openborvariant("gfx_y_offset");
    int white=rgbcolor(255,255,255);
    // The facade shares the hills layer, which scrolls horizontally only.
    void temple=getlocalvar("ariesShadeTemple");
    if(temple==NULL()){
        temple=loadsprite("data/bgs/temple1/grass/hills-base.png");
        if(temple!=NULL())setlocalvar("ariesShadeTemple",temple);
    }
    clearscreen(canvas);
    changedrawmethod(NULL(),"reset",1);
    // Use the entire near layer and the same foliage frame as drawAriesGrass.
    int cliffX=trunc(-openborvariant("xpos"));
    int frame=trunc(openborvariant("elapsed_time")*4.0/openborvariant("game_speed"))%12;
    void shrubs=ariesGrassFrame("hills",frame);
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"fillcolor",white);
    if(temple!=NULL())drawspritetoscreen(temple,canvas,cliffX,0);
    if(shrubs!=NULL())drawspritetoscreen(shrubs,canvas,cliffX,106);
    changedrawmethod(NULL(),"reset",1);
    drawboxtoscreen(canvas,0,283-cy,864,207,white,0);
    int i;
    for(i=0;i<openborvariant("ent_max");i++){
        void actor=getentity(i);
        if(actor==NULL() || !getentityproperty(actor,"exists"))continue;
        int kind=getentityproperty(actor,"type");
        if(kind!=openborconstant("TYPE_PLAYER") && kind!=openborconstant("TYPE_ENEMY"))continue;
        void art=getentityproperty(actor,"sprite");
        if(art==NULL())continue;
        int flip=!getentityproperty(actor,"direction");
        changedrawmethod(NULL(),"reset",1);
        changedrawmethod(NULL(),"enabled",1);
        if(getdrawmethod(actor,"enabled")){
            flip=flip!=(getdrawmethod(actor,"flipx")!=0);
            changedrawmethod(NULL(),"scalex",getdrawmethod(actor,"scalex"));
            changedrawmethod(NULL(),"scaley",getdrawmethod(actor,"scaley"));
        }
        changedrawmethod(NULL(),"flipx",flip);
        changedrawmethod(NULL(),"fillcolor",white);
        drawspritetoscreen(art,canvas,trunc(getentityproperty(actor,"x"))-cx,
            trunc(getentityproperty(actor,"z")-getentityproperty(actor,"a"))-cy);
    }
    float wind=openborvariant("elapsed_time")*4.0/30.0*1.2375;
    // Space the same 1536 px of shadows over 2560 px without changing the wind.
    int x=(cx+trunc(wind*1536.0/900)+365)%2560;
    changedrawmethod(NULL(),"reset",1);
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"alpha",2);
    changedrawmethod(NULL(),"scaley",344);
    drawspritetoscreen(shade,canvas,-x,12-cy);
    if(x>1696)drawspritetoscreen(shade,canvas,2560-x,12-cy);
    changedrawmethod(NULL(),"scaley",256);
    changedrawmethod(NULL(),"transbg",1);
    drawscreen(canvas,0,0,openborvariant("PLAYER_MAX_Z")+1200);
    changedrawmethod(NULL(),"reset",1);
}

void main()
{
    if(openborvariant("game_paused")) return;

    drawAriesGrass();
    drawAriesBirds(210);
    drawAriesCloudShade();
    drawAriesOpeningFlare();

    int top = openborvariant("PLAYER_MIN_Z") + 2;
    int bottom = openborvariant("PLAYER_MAX_Z") - 11;
    drawGroundPebbles(openborvariant("elapsed_time"), top, bottom, 60, "data/bgs/temple1/ground-pebbles", rgbcolor(35, 49, 82));
}

void ondestroy()
{
    void shade=getlocalvar("ariesShade");
    void canvas=getlocalvar("ariesShadeCanvas");
    void temple=getlocalvar("ariesShadeTemple");
    if(temple!=NULL())free(temple);
    if(shade!=NULL())free(shade);
    if(canvas!=NULL())free(canvas);
    freeRoadFaunaKind("bird");
    freeGroundPebbles();
    freeAriesGrass();
    void flare = getlocalvar("aries_opening_flare");
    if(flare != NULL())free(flare);
    setlocalvar("aries_opening_flare", NULL());
}

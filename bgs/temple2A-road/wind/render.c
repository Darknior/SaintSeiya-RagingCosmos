#import "data/bgs/temple2A-road/cloud-scroll.c"
#import "data/bgs/temple2A-road/fauna/render.c"

void roadWindLayer(void layer, int tiles, int frame, int cameraX, int originY, int depth)
{
    int first = trunc(cameraX / 900.0);
    int last = trunc((cameraX + openborvariant("hresolution")) / 900.0);
    int tile;
    for(tile = first; tile <= last && tile < tiles; tile++){
        if(tile < 0)continue;
        void key = layer + "-" + tile + "-" + frame;
        void sprite = getlocalvar(key);
        if(sprite == NULL()){
            sprite = loadsprite("data/bgs/temple2A-road/wind/" + key + ".png");
            setlocalvar(key, sprite);
        }
        if(sprite != NULL()){
            drawsprite(sprite, tile * 900 - cameraX, originY, depth);
        }
    }
}

void drawRoadOpeningFlare()
{
    int now = openborvariant("elapsed_time");
    int speed = openborvariant("game_speed");
    float seconds = now * 1.0 / speed;
    // Hold through the stage fade-in, then ease the light down to zero.
    if(seconds >= 9.0)return;
    float fade = 1.0;
    if(seconds > 3.5)fade = (9.0-seconds)/5.5;
    fade = fade*fade*(3.0-2.0*fade);

    void flare = getlocalvar("road_opening_flare");
    if(flare == NULL()){
        flare = loadsprite("data/bgs/temple2A-road/sunlights.png");
        if(flare == NULL())return;
        setlocalvar("road_opening_flare", flare);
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

void main()
{
    int frame = trunc(openborvariant("elapsed_time") * 3.0 / openborvariant("game_speed")) % 6;
    float camera = openborvariant("xpos");
    int shakeX = openborvariant("gfx_x_offset");
    int shakeY = openborvariant("gfx_y_offset");
    int groundY = shakeY - trunc(openborvariant("ypos"));

    scrollRoadClouds();
    changedrawmethod(NULL(), "reset", 1);
    if(!openborvariant("game_paused")){
        drawRoadOpeningFlare();
        roadWindLayer("road", 10, frame, trunc(camera) - shakeX, groundY,
            openborvariant("panel_z") + 1);
        roadWindLayer("aligned-front", 10, frame, trunc(camera) - shakeX, groundY + 250,
            getlayerproperty("fglayer", 0, "z") + 1);
    }
    drawRoadFauna();
}

void freeRoadWindLayer(void layer, int tiles)
{
    int tile;
    int frame;
    for(tile = 0; tile < tiles; tile++){
        for(frame = 0; frame < 6; frame++){
            void sprite = getlocalvar(layer + "-" + tile + "-" + frame);
            if(sprite != NULL())free(sprite);
        }
    }
}

void ondestroy()
{
    freeRoadWindLayer("road", 10);
    freeRoadWindLayer("aligned-front", 10);
    freeRoadFauna();
    void flare = getlocalvar("road_opening_flare");
    if(flare != NULL())free(flare);
    setlocalvar("road_opening_flare", NULL());
}

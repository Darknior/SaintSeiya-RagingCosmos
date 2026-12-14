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
}

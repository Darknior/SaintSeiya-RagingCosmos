void drawRoadAnimal(void kind, int frame, int x, int y, int depth, int flip)
{
    if(x < -30 || x >= openborvariant("hresolution"))return;
    void key = "fauna-" + kind + "-" + frame;
    void sprite = getlocalvar(key);
    if(sprite == NULL()){
        sprite = loadsprite("data/bgs/temple2A-road/fauna/" + kind + "-" + frame + ".png");
        setlocalvar(key, sprite);
    }
    if(sprite != NULL()){
        changedrawmethod(NULL(), "flipx", flip);
        if(getglobalvar("special_covers_scenery") && depth > openborvariant("hole_z")){
            depth = openborvariant("hole_z");
        }
        drawsprite(sprite, x, y, depth);
        changedrawmethod(NULL(), "reset", 1);
    }
}

void drawRoadFauna()
{
    float t = openborvariant("elapsed_time") * 1.0 / openborvariant("game_speed");
    int cameraX = trunc(openborvariant("xpos"));
    int cameraY = trunc(openborvariant("ypos"));
    int shakeX = openborvariant("gfx_x_offset");
    int shakeY = openborvariant("gfx_y_offset");
    int fly = trunc(t * 42);
    int skyDepth = openborvariant("panel_z") - 1;
    int i;
    for(i = 0; i < 4; i++){
        int span = openborvariant("hresolution") + 440;
        int x = (fly + 260 + i * 36 + (i / 2) * 146 - trunc(cameraX * 0.26)) % span;
        if(x < 0)x += span;
        int birdFrame = (trunc(t * 11) + i * 2) % 6;
        int y = 44 + i * 8 + trunc(sin(t * 0.9 + i * 0.7) * 12);
        drawRoadAnimal("bird", birdFrame, x - 180, y, skyDepth, 0);
    }

    int groundCamera = cameraX - shakeX;
    int groundY = shakeY - cameraY;
    int travel = trunc(t * 26) % 200;
    int turn = travel >= 100;
    int run = travel;
    if(turn)run = 199 - travel;
    int frame = trunc(t * 10) % 6;
    drawRoadAnimal("squirrel", frame, 560 + run - groundCamera, 326 + groundY - trunc(run * 0.13), 350 - trunc(run * 0.13), turn);
    drawRoadAnimal("squirrel", (frame + 3) % 6, 4540 + run - groundCamera, 290 + groundY - trunc(run * 0.10), 314 - trunc(run * 0.10), turn);
    drawRoadAnimal("squirrel", frame, 7490 + run - groundCamera, 270 + groundY, 294, turn);

    int hop = trunc(t * 4 + 0.5) % 32;
    int frogTurn = hop >= 16;
    int crossed = hop;
    if(frogTurn)crossed = 31 - hop;
    int frogFrame = trunc(t * 24 + 3) % 6;
    int frogDepth = 358 + crossed * 5;
    drawRoadAnimal("frog", frogFrame, 5785 + crossed * 6 - groundCamera, frogDepth + groundY - 17, frogDepth, frogTurn);
}

void freeRoadFaunaKind(void kind)
{
    int frame;
    for(frame = 0; frame < 6; frame++){
        void sprite = getlocalvar("fauna-" + kind + "-" + frame);
        if(sprite != NULL())free(sprite);
    }
}

void freeRoadFauna()
{
    freeRoadFaunaKind("bird");
    freeRoadFaunaKind("squirrel");
    freeRoadFaunaKind("frog");
}

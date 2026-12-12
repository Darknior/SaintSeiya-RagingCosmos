void ariesGrassFrame(void type, int frame)
{
    void key = "aries_grass_" + type + "_" + frame;
    void sprite = getlocalvar(key);
    if(sprite == NULL()){
        sprite = loadsprite("data/bgs/temple1/grass/" + type + "-" + frame + ".png");
        setlocalvar(key, sprite);
    }
    return sprite;
}

void drawAriesGrass()
{
    int frame = trunc(openborvariant("elapsed_time") * 4.0 / openborvariant("game_speed")) % 12;
    void ground = ariesGrassFrame("ground", frame);
    void front = ariesGrassFrame("front", frame);
    void ridge = ariesGrassFrame("ridge", frame);
    void hills = ariesGrassFrame("hills", frame);

    changedrawmethod(NULL(), "reset", 1);
    float cameraX = openborvariant("xpos");
    float cameraY = openborvariant("ypos");
    int shakeX = openborvariant("gfx_x_offset");
    int shakeY = openborvariant("gfx_y_offset");
    if(ridge != NULL()){
        float ratio = getlayerproperty("generic", 0, "xratio");
        int depth = getlayerproperty("generic", 0, "z") + 1;
        drawsprite(ridge, trunc(-cameraX * (1 - ratio)), 0, depth);
    }
    if(hills != NULL()){
        int depth = getlayerproperty("generic", 2, "z") + 1;
        drawsprite(hills, trunc(-cameraX), 106, depth);
    }
    if(ground != NULL()){
        drawsprite(ground, trunc(-cameraX) + shakeX, trunc(-cameraY) + shakeY + 288,
            openborvariant("panel_z") + 1);
    }
    if(front != NULL()){
        // Match the native front panel's parallax and repeat.
        float ratio = getlayerproperty("frontpanel", 0, "xratio");
        int x = trunc(-cameraX * (1 - ratio)) + shakeX;
        int depth = getlayerproperty("frontpanel", 0, "z") + 1;
        drawsprite(front, x, shakeY + 345, depth);
        if(x + 1380 < openborvariant("hresolution")){
            drawsprite(front, x + 1380, shakeY + 345, depth);
        }
    }
}

void freeAriesGrassSet(void type)
{
    int frame;
    for(frame = 0; frame < 12; frame++){
        void sprite = getlocalvar("aries_grass_" + type + "_" + frame);
        if(sprite != NULL()) free(sprite);
    }
}

void freeAriesGrass()
{
    freeAriesGrassSet("ground");
    freeAriesGrassSet("front");
    freeAriesGrassSet("ridge");
    freeAriesGrassSet("hills");
}

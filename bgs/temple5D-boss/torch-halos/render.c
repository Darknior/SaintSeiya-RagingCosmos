#import "data/scripts/library/ground_pebbles.c"

void main()
{
    if(openborvariant("game_paused")) return;

    int now = openborvariant("elapsed_time");
    drawGroundPebbles(now, 380, 473, 60, "data/bgs/temple5D-boss/ground-pebbles", rgbcolor(86, 42, 36));
    void start = getlocalvar("lion_torch_start");
    if(start == NULL() || start > now){
        start = now;
        setlocalvar("lion_torch_start", start);
    }

    float seconds = (now - start) * 1.0 / openborvariant("game_speed");
    int haloTick = trunc(seconds * 16);
    int flameTick = trunc(seconds * 6.25);
    int cameraX = trunc(-openborvariant("xpos") + openborvariant("gfx_x_offset"));
    int cameraY = trunc(-openborvariant("ypos") + openborvariant("gfx_y_offset"));
    int layer = openborvariant("hole_z") + 1;

    changedrawmethod(NULL(), "reset", 1);
    changedrawmethod(NULL(), "enabled", 1);
    changedrawmethod(NULL(), "alpha", 1);
    drawTorch(cameraX + 125, cameraY, layer, haloTick, flameTick);
    drawTorch(cameraX + 474, cameraY, layer, haloTick + 3, flameTick + 2);
    drawTorch(cameraX + 793, cameraY, layer, haloTick + 7, flameTick + 4);
    drawTorch(cameraX + 1092, cameraY, layer, haloTick + 10, flameTick + 6);
    changedrawmethod(NULL(), "reset", 1);
}

void drawTorch(int x, int y, int layer, int haloTick, int flameTick)
{
    drawTorchFrame("halo-", haloTick % 12, x - 90, y + 10, layer);
    drawTorchFrame("fire-", flameTick % 8, x - 10, y + 71, layer + 1);
}

void drawTorchFrame(void prefix, int frame, int x, int y, int layer)
{
    void key = prefix + frame;
    void sprite = getlocalvar(key);
    if(sprite == NULL()){
        sprite = loadsprite("data/bgs/temple5D-boss/torch-halos/" + key + ".png");
        if(sprite == NULL()) return;
        setlocalvar(key, sprite);
    }
    drawsprite(sprite, x, y, layer);
}

void ondestroy()
{
    freeGroundPebbles();
    int frame;
    for(frame = 0; frame < 12; frame++){
        void halo = getlocalvar("halo-" + frame);
        if(halo != NULL()) free(halo);
    }
    for(frame = 0; frame < 8; frame++){
        void fire = getlocalvar("fire-" + frame);
        if(fire != NULL()) free(fire);
    }
}

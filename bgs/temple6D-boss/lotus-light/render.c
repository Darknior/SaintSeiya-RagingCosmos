void drawLotusLight()
{
    int tick = openborvariant("elapsed_time");
    int frame = trunc(tick * 12.0 / openborvariant("game_speed")) % 18;
    void key = "lotus_light_" + frame;
    void sprite = getlocalvar(key);
    if(sprite == NULL()){
        sprite = loadsprite("data/bgs/temple6D-boss/lotus-light/light-" + frame + ".png");
        if(sprite == NULL()) return;
        setlocalvar(key, sprite);
    }

    int x = trunc(480 - openborvariant("xpos") + openborvariant("gfx_x_offset"));
    int y = trunc(102 - openborvariant("ypos") + openborvariant("gfx_y_offset"));
    changedrawmethod(NULL(), "reset", 1);
    changedrawmethod(NULL(), "enabled", 1);
    changedrawmethod(NULL(), "alpha", 1);
    drawsprite(sprite, x, y, openborvariant("hole_z") + 1);
    changedrawmethod(NULL(), "reset", 1);
}

void freeLotusLight()
{
    int frame;
    for(frame = 0; frame < 18; frame++){
        void sprite = getlocalvar("lotus_light_" + frame);
        if(sprite != NULL()) free(sprite);
    }
}

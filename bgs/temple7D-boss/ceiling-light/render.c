void main()
{
    int now = openborvariant("elapsed_time");
    int frame = trunc(now * 5.2 / openborvariant("game_speed")) % 16;
    void key = "libra_ceiling_light_" + frame;
    void sprite = getlocalvar(key);
    if(sprite == NULL()){
        sprite = loadsprite("data/bgs/temple7D-boss/ceiling-light/beam-" + frame + ".png");
        if(sprite == NULL()) return;
        setlocalvar(key, sprite);
    }

    int x = trunc(-openborvariant("xpos") + openborvariant("gfx_x_offset"));
    int y = trunc(-openborvariant("ypos") + openborvariant("gfx_y_offset"));
    changedrawmethod(NULL(), "reset", 1);
    changedrawmethod(NULL(), "enabled", 1);
    changedrawmethod(NULL(), "alpha", 1);
    drawsprite(sprite, x, y, openborvariant("panel_z") + 1);
    changedrawmethod(NULL(), "reset", 1);
}

void ondestroy()
{
    int frame;
    for(frame = 0; frame < 16; frame++){
        void sprite = getlocalvar("libra_ceiling_light_" + frame);
        if(sprite != NULL()) free(sprite);
    }
}

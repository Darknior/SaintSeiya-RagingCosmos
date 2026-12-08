void drawFloorCrosses(int elapsed)
{
    int frame = trunc(elapsed * 100.0 / (8 * openborvariant("game_speed"))) % 24 + 1;
    void key = "floor_cross_frame_" + frame;
    void sprite = getlocalvar(key);

    if(sprite == NULL()){
        void number = "" + frame;
        if(frame < 10) number = "0" + frame;
        sprite = loadsprite("data/bgs/temple3D-boss/floor-crosses/crosses-" + number + ".png");
        if(sprite == NULL()) return;
        setlocalvar(key, sprite);
    }

    // Match the hall panel's world position and camera displacement.
    int x = trunc(-openborvariant("xpos") + openborvariant("gfx_x_offset"));
    int y = trunc(320 - openborvariant("ypos") + openborvariant("gfx_y_offset"));
    changedrawmethod(NULL(), "enabled", 0);
    drawsprite(sprite, x, y, openborvariant("hole_z") + 1);
}

void ondestroy()
{
    int frame;
    for(frame = 1; frame <= 24; frame++){
        void sprite = getlocalvar("floor_cross_frame_" + frame);
        if(sprite != NULL()) free(sprite);
    }
}

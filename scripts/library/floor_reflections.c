void drawSurfaceReflections(int depth)
{
    float cameraX = openborvariant("xpos") - openborvariant("gfx_x_offset");
    float cameraY = openborvariant("ypos") - openborvariant("gfx_y_offset");
    int width = openborvariant("hresolution");
    int height = openborvariant("vresolution");
    void reflection = getlocalvar("floor_reflection_screen");
    if(reflection == NULL()){
        reflection = allocscreen(width, height);
        if(reflection == NULL()) return;
        setlocalvar("floor_reflection_screen", reflection);
    }
    clearscreen(reflection);
    int speed = openborvariant("game_speed");
    int blink = !openborvariant("game_paused") &&
        openborvariant("elapsed_time") % (speed / 10) < speed / 20;

    int i;
    for(i = 0; i < openborvariant("ent_max"); i++){
        void actor = getentity(i);
        if(actor == NULL() || !getentityproperty(actor, "exists")) continue;
        if(!getentityproperty(actor, "gfxshadow")) continue;
        if(blink && getentityproperty(actor, "blink")) continue;

        float z = getentityproperty(actor, "z");
        float altitude = getentityproperty(actor, "a");
        if(z < 0 || altitude < 0) continue;

        int flipX = !getentityproperty(actor, "direction");
        int flipY = 1;
        int scaleX = 256;
        int scaleY = 100;
        int shear = 100;
        int rotation = 0;
        void palette = getentityproperty(actor, "colourmap");

        changedrawmethod(NULL(), "reset", 1);
        changedrawmethod(NULL(), "enabled", 1);
        changedrawmethod(NULL(), "alpha", 0);

        if(getdrawmethod(actor, "enabled")){
            scaleX = getdrawmethod(actor, "scalex");
            scaleY = getdrawmethod(actor, "scaley") * 100 / 256;
            flipX = flipX != (getdrawmethod(actor, "flipx") != 0);
            flipY = !getdrawmethod(actor, "flipy");
            shear += getdrawmethod(actor, "shiftx");
            rotation = getdrawmethod(actor, "rotate");
            if(!getentityproperty(actor, "direction") && getdrawmethod(actor, "fliprotate")){
                rotation = 360 - rotation;
            }

            void table = getdrawmethod(actor, "table");
            int remap = getdrawmethod(actor, "remap");
            if(table != NULL()) palette = table;
            else if(remap >= 0) palette = getentityproperty(actor, "colourtable", remap - 1);

            changedrawmethod(NULL(), "tintmode", getdrawmethod(actor, "tintmode"));
            changedrawmethod(NULL(), "tintcolor", getdrawmethod(actor, "tintcolor"));
            changedrawmethod(NULL(), "fillcolor", getdrawmethod(actor, "fillcolor"));
        }

        if(scaleX == 0 || scaleY == 0) continue;
        changedrawmethod(NULL(), "table", palette);
        changedrawmethod(NULL(), "scalex", scaleX);
        changedrawmethod(NULL(), "scaley", scaleY);
        changedrawmethod(NULL(), "flipx", flipX);
        changedrawmethod(NULL(), "flipy", flipY);
        changedrawmethod(NULL(), "shiftx", shear);
        changedrawmethod(NULL(), "rotate", rotation);
        changedrawmethod(NULL(), "centery", flipY ? -trunc(altitude) : trunc(altitude));
        drawspritetoscreen(getentityproperty(actor, "sprite"), reflection,
            trunc(getentityproperty(actor, "x") - cameraX), trunc(z - cameraY - depth));
    }
    changedrawmethod(NULL(), "reset", 1);
    // Average with black twice to retain 25% of the tinted pixels.
    drawboxtoscreen(reflection, 0, 0, width, height, rgbcolor(0, 0, 0), 6);
    drawboxtoscreen(reflection, 0, 0, width, height, rgbcolor(0, 0, 0), 6);
    drawscreen(reflection, 0, 0, openborvariant("shadow_z"), 1);
}

void drawFloorReflections()
{
    drawSurfaceReflections(0);
}

void freeFloorReflections()
{
    void reflection = getlocalvar("floor_reflection_screen");
    if(reflection != NULL()) free(reflection);
    setlocalvar("floor_reflection_screen", NULL());
}

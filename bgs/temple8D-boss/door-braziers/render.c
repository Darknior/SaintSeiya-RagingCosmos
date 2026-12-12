#import "data/scripts/library/floor_reflections.c"
#import "data/scripts/library/live_entity.c"
#import "data/scripts/library/ground_pebbles.c"

void drawScorpioBrazier(int frame, int x, int foot, int layer)
{
    void key = "center-" + frame;
    void sprite = getlocalvar(key);
    if(sprite == NULL()){
        sprite = loadsprite("data/bgs/temple8D-boss/door-braziers/" + key + ".png");
        if(sprite == NULL()) return;
        setlocalvar(key, sprite);
    }
    int tabletop = foot - 20;
    changedrawmethod(NULL(), "enabled", 1);
    changedrawmethod(NULL(), "alpha", 1);
    void recess = getlocalvar("scorpio_recess_floor");
    if(recess == NULL()){
        recess = loadsprite("data/bgs/temple8D-boss/door-braziers/recess-floor.png");
        if(recess != NULL()) setlocalvar("scorpio_recess_floor", recess);
    }
    if(recess != NULL()) drawsprite(recess, x - 55, foot - 53, layer - 1);
    drawsprite(sprite, x - 48, tabletop - 108, layer);
    changedrawmethod(NULL(), "reset", 1);

    void basin = getlocalvar("scorpio_basin");
    if(basin == NULL()){
        basin = loadsprite("data/bgs/temple8D-boss/door-braziers/basin.png");
        if(basin == NULL()) return;
        setlocalvar("scorpio_basin", basin);
    }
    void table = getlocalvar("scorpio_stone_table");
    if(table == NULL()){
        table = loadsprite("data/bgs/temple8D-boss/door-braziers/stone-table.png");
        if(table != NULL()) setlocalvar("scorpio_stone_table", table);
    }
    if(table != NULL()) drawsprite(table, x - 26, foot - 22, layer + 1);
    drawsprite(basin, x - 15, tabletop - 37, layer + 2);
}

void drawScorpioPillarLight(int frame, int x, int y, int layer)
{
    void key = "pillar-light-" + frame;
    void sprite = getlocalvar(key);
    if(sprite == NULL()){
        sprite = loadsprite("data/bgs/temple8D-boss/door-braziers/" + key + ".png");
        if(sprite == NULL()) return;
        setlocalvar(key, sprite);
    }
    drawsprite(sprite, x, y, layer);
}

void main()
{
    if(openborvariant("game_paused")) return;
    drawFloorReflections();

    int now = openborvariant("elapsed_time");
    int frame = trunc(now * 12.0 / openborvariant("game_speed")) % 8;
    int x = trunc(-openborvariant("xpos") + openborvariant("gfx_x_offset"));
    int y = trunc(-openborvariant("ypos") + openborvariant("gfx_y_offset"));
    int layer = openborvariant("panel_z") + 1;

    changedrawmethod(NULL(), "reset", 1);
    int lightFrame = trunc(now * 12.0 / openborvariant("game_speed")) % 12;
    drawScorpioPillarLight(lightFrame, x, y, layer);
    drawScorpioBrazier(frame, x + 756, y + 303, layer + 2);
    drawGroundPebbles(now, 380, 473, 36, "data/bgs/temple8D-boss/ground-pebbles", rgbcolor(13, 18, 49));
}

void ondestroy()
{
    freeFloorReflections();
    // Keep the rise pose through the last rendered frame, then restore the real player.
    void player = liveEntity(getglobalvar("milo_rise_player"));
    if(player != NULL() && getentityproperty(player, "z") == -999){
        changeentityproperty(player, "z", getglobalvar("milo_rise_player_z"));
    }
    setglobalvar("milo_rise_player", NULL());
    setglobalvar("milo_rise_player_z", NULL());
    setglobalvar("milo_rise_actor", NULL());
    setglobalvar("milo_rise_blood", NULL());
    setglobalvar("milo_rise_pool", NULL());
    freeGroundPebbles();
    void recess = getlocalvar("scorpio_recess_floor");
    if(recess != NULL()) free(recess);
    void basin = getlocalvar("scorpio_basin");
    if(basin != NULL()) free(basin);
    void table = getlocalvar("scorpio_stone_table");
    if(table != NULL()) free(table);
    int frame;
    for(frame = 0; frame < 12; frame++){
        void light = getlocalvar("pillar-light-" + frame);
        if(light != NULL()) free(light);
    }
    for(frame = 0; frame < 8; frame++){
        void center = getlocalvar("center-" + frame);
        if(center != NULL()) free(center);
    }
}

#import "data/scripts/library/ground_pebbles.c"

void drawPiscesArchLight(int now)
{
    int frame = trunc(now * 4.5 / openborvariant("game_speed")) % 12;
    void key = "pisces_arch_light_" + frame;
    void sprite = getlocalvar(key);
    if(sprite == NULL()){
        sprite = loadsprite("data/bgs/temple12D-boss/arch-light/arch-" + frame + ".png");
        if(sprite == NULL()) return;
        setlocalvar(key, sprite);
    }

    int x = trunc(-openborvariant("xpos"));
    changedrawmethod(NULL(), "reset", 1);
    changedrawmethod(NULL(), "enabled", 1);
    changedrawmethod(NULL(), "alpha", 1);
    drawsprite(sprite, x, 0, openborvariant("panel_z") + 1);
    changedrawmethod(NULL(), "reset", 1);
}

void main()
{
    if(openborvariant("game_paused")) return;

    int now = openborvariant("elapsed_time");
    drawPiscesArchLight(now);
    drawGroundScatter(now, 394, 475, 120, "data/bgs/temple12D-boss/ground-roses",
        rgbcolor(18, 38, 34), "rose-", 0.60, 0);
}

void ondestroy()
{
    freeGroundPebbles();
    int frame;
    for(frame = 0; frame < 12; frame++){
        void sprite = getlocalvar("pisces_arch_light_" + frame);
        if(sprite != NULL()) free(sprite);
    }
}

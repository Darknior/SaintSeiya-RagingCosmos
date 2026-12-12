#import "data/bgs/temple6D-boss/storm/render.c"
#import "data/scripts/library/ground_pebbles.c"
#import "data/bgs/temple6D-boss/shaka-aftermath.c"
#import "data/bgs/temple6D-boss/ikki-after-vision/render.c"
#import "data/bgs/temple6D-boss/lotus-light/render.c"

void main()
{
    if(openborvariant("game_paused")) return;

    drawVirgoStorm();
    drawLotusLight();
    drawGroundPebbles(openborvariant("elapsed_time"), 392, 473, 24, "data/bgs/temple6D-boss/ground-pebbles", rgbcolor(13, 38, 57));

    int showIkki = 0;
    int showAftermath = 0;
    int i;
    for(i = 0; i < openborvariant("ent_max"); i++){
        void dialogue = getentity(i);
        if(dialogue == NULL() || !getentityproperty(dialogue, "exists")) continue;
        void name = getentityproperty(dialogue, "defaultname");
        if(name != "dialog_shaka1" && name != "dialog_shaka2" &&
           name != "dialog_shaka3" && name != "dialog_shaka4") continue;

        int page = getentityproperty(dialogue, "animpos");
        if(name == "dialog_shaka1" && page < 7) drawShakaIntro(dialogue, page);
        if((name == "dialog_shaka2" && page >= 4) || (name == "dialog_shaka3" && page < 4)) showIkki = 1;
        if((name == "dialog_shaka3" && page >= 4) || name == "dialog_shaka4") showAftermath = 1;
    }
    drawIkkiAfterVision(showIkki && !showAftermath, showAftermath);
    drawShakaAftermath(showAftermath);
    drawVirgoEntranceFade();
}

void drawVirgoEntranceFade()
{
    int now=openborvariant("ticks");
    void start=getlocalvar("virgo_entrance_fade_start");
    if(start==NULL()){
        start=now;
        setlocalvar("virgo_entrance_fade_start",start);
    }
    int elapsed=now-start;
    int duration=700;
    if(elapsed>=duration)return;

    // Multiply the scene and HUD by an increasing gray value under Pause.
    int shade=elapsed*255/duration;
    int blend=2;
    if(shade==0)blend=0;
    drawbox(0,0,openborvariant("hresolution"),openborvariant("vresolution"),
            1000000100,rgbcolor(shade,shade,shade),blend);
}

void drawShakaIntro(void dialogue, int page)
{
    int now = openborvariant("elapsed_time");
    int speed = openborvariant("game_speed");
    float x = 600;
    float foot = 272;
    int frame;

    if(page < 2){
        int wave = trunc(now * 8.0 / speed) % 16;
        int bob = wave;
        if(wave > 8) bob = 16 - wave;
        foot -= bob;
        frame = 0;
        setentityvar(dialogue, "shaka_hover_foot", foot);
    }else{
        void landing = getentityvar(dialogue, "shaka_landing_tick");
        if(landing == NULL()){
            landing = now;
            setentityvar(dialogue, "shaka_landing_tick", landing);
        }
        float elapsed = (now - landing) * 1.0 / speed;
        if(elapsed < 1.0){
            void hoverFoot = getentityvar(dialogue, "shaka_hover_foot");
            if(hoverFoot == NULL()) hoverFoot = foot;
            float progress = elapsed * elapsed * (3 - 2 * elapsed);
            frame = 3 + trunc(elapsed * 9);
            x += 70 * progress;
            foot = hoverFoot + (380 - hoverFoot) * progress;
        }else{
            frame = 12 + trunc((elapsed - 1.0) * 4) % 4;
            x = 670;
            foot = 380;
        }
    }

    void key = "shaka_intro_" + frame;
    void sprite = getlocalvar(key);
    if(sprite == NULL()){
        sprite = loadsprite("data/bgs/temple6D-boss/shaka-intro/pose-" + frame + ".png");
        if(sprite == NULL()) return;
        setlocalvar(key, sprite);
    }

    int sx = trunc(x - 100 - openborvariant("xpos") + openborvariant("gfx_x_offset"));
    int sy = trunc(foot - 127 - openborvariant("ypos") + openborvariant("gfx_y_offset"));
    changedrawmethod(NULL(), "reset", 1);
    drawsprite(sprite, sx, sy, openborvariant("hole_z") + 20);
}

void ondestroy()
{
    freeVirgoStorm();
    freeGroundPebbles();
    freeLotusLight();
    freeIkkiAfterVision();
    drawShakaAftermath(0);

    int i;
    for(i = 0; i < 16; i++){
        void sprite = getlocalvar("shaka_intro_" + i);
        if(sprite != NULL()) free(sprite);
    }
}

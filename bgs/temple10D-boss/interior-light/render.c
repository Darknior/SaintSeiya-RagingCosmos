#import "data/scripts/library/ground_pebbles.c"

void drawCapricornSun(int now)
{
    void sky = openborvariant("background");
    if(sky == NULL()) return;

    // Draw the loaded background at its original depth using the live clock.
    changelayerproperty("background", 0, "enabled", 0);
    int x = getlayerproperty("background", 0, "xoffset");
    int y = getlayerproperty("background", 0, "zoffset");
    int z = getlayerproperty("background", 0, "z");

    changedrawmethod(NULL(), "reset", 1);
    changedrawmethod(NULL(), "enabled", 1);
    changedrawmethod(NULL(), "watermode", 1);
    changedrawmethod(NULL(), "amplitude", 4);
    changedrawmethod(NULL(), "wavelength", 15);
    changedrawmethod(NULL(), "wavespeed", 0.5);
    changedrawmethod(NULL(), "wavetime", now);
    drawscreen(sky, x, y, z);
    changedrawmethod(NULL(), "reset", 1);
}

// Temporary trace for the intermittent Temple 10D hit issue.
void traceCapricornCombat(int now)
{
    if(openborvariant("textbox")) return;
    void next = getlocalvar("capricorn_hit_trace_next");
    if(next != NULL() && now < next) return;
    setlocalvar("capricorn_hit_trace_next", now + openborvariant("game_speed") / 8);

    void shura = NULL();
    int index;
    for(index = 0; index < openborvariant("ent_max"); index++){
        void candidate = getentity(index);
        if(candidate == NULL() || !getentityproperty(candidate, "exists")) continue;
        if(!getentityproperty(candidate, "boss") || getentityproperty(candidate, "health") <= 0) continue;
        shura = candidate;
        break;
    }
    if(shura == NULL()) return;

    int attacking = getentityproperty(shura, "aiflag", "attacking");
    for(index = 0; index < 4; index++){
        void fighter = getplayerproperty(index, "entity");
        if(fighter == NULL() || !getentityproperty(fighter, "exists")) continue;
        int hp = getentityproperty(fighter, "health");
        void lastHp = getentityvar(fighter, "capricorn_trace_hp");
        int invincible = getentityproperty(fighter, "invincible");
        int vulnerable = getentityproperty(fighter, "vulnerable");
        if(lastHp != hp || attacking || invincible){
            int dx = trunc(getentityproperty(fighter, "x") - getentityproperty(shura, "x"));
            int dz = trunc(getentityproperty(fighter, "z") - getentityproperty(shura, "z"));
            int direction = getentityproperty(shura, "direction");
            int block = getentityproperty(fighter, "aiflag", "blocking");
            int shuraAnim = getentityproperty(shura, "animationid");
            int shuraFrame = getentityproperty(shura, "animpos");
            int fighterAnim = getentityproperty(fighter, "animationid");
            int invUntil = getentityproperty(fighter, "invinctime");
            log("[Temple10D hit] t="+now+" p="+index+" hp="+hp+" inv="+invincible+" until="+invUntil+
                " vulnerable="+vulnerable+" block="+block+" playerAnim="+fighterAnim+
                " bossAnim="+shuraAnim+" frame="+shuraFrame+" dir="+direction+" dx="+dx+" dz="+dz+"\n");
        }
        setentityvar(fighter, "capricorn_trace_hp", hp);
    }
}

void drawCapricornFissure(int now)
{
    int frame = trunc(now * 5.3125 / openborvariant("game_speed")) % 14;
    void key = "capricorn_lava_glow_" + frame;
    void sprite = getlocalvar(key);
    if(sprite == NULL()){
        sprite = loadsprite("data/bgs/temple10D-boss/lava-fissure/glow-" + frame + ".png");
        if(sprite == NULL()) return;
        setlocalvar(key, sprite);
    }

    int x = trunc(-openborvariant("xpos") + openborvariant("gfx_x_offset"));
    int y = 300 + trunc(-openborvariant("ypos") + openborvariant("gfx_y_offset"));
    changedrawmethod(NULL(), "reset", 1);
    changedrawmethod(NULL(), "enabled", 1);
    changedrawmethod(NULL(), "alpha", 1);
    drawsprite(sprite, x, y, openborvariant("panel_z") + 1);
    changedrawmethod(NULL(), "reset", 1);
}

void main()
{
    if(openborvariant("game_paused")) return;

    int now = openborvariant("elapsed_time");
    drawCapricornSun(now);
    drawCapricornFissure(now);
    drawGroundPebbles(now, 368, 473, 60, "data/bgs/temple10D-boss/interior-light", rgbcolor(48, 25, 34));
    traceCapricornCombat(now);
    int frame = trunc(now * 8.0 / openborvariant("game_speed")) % 16;
    void sprite = getlocalvar("capricorn_beam_" + frame);
    if(sprite == NULL()){
        sprite = loadsprite("data/bgs/temple10D-boss/interior-light/beam-" + frame + ".png");
        if(sprite == NULL()) return;
        setlocalvar("capricorn_beam_" + frame, sprite);
    }

    // Match the interior layer's camera ratio, offset and screen shake.
    int x = 872 + trunc(-7 - openborvariant("xpos") * 0.96) + openborvariant("gfx_x_offset");
    int y = trunc(-openborvariant("ypos")) + openborvariant("gfx_y_offset");
    changedrawmethod(NULL(), "reset", 1);
    changedrawmethod(NULL(), "enabled", 1);
    changedrawmethod(NULL(), "alpha", 1);
    drawsprite(sprite, x, y, openborvariant("hole_z") + 1);
    changedrawmethod(NULL(), "reset", 1);
}

void ondestroy()
{
    freeGroundPebbles();
    int frame;
    for(frame = 0; frame < 14; frame++){
        void glow = getlocalvar("capricorn_lava_glow_" + frame);
        if(glow != NULL()) free(glow);
    }
    for(frame = 0; frame < 16; frame++){
        void sprite = getlocalvar("capricorn_beam_" + frame);
        if(sprite != NULL()) free(sprite);
    }
}

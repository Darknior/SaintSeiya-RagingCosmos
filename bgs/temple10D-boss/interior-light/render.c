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

void drawCapricornPebbles(int now)
{
    int shakeX = openborvariant("gfx_x_offset");
    int shakeY = openborvariant("gfx_y_offset");
    void lastY = getlocalvar("pebble_shake_y");
    int lastX = getlocalvar("pebble_shake_x");
    void start = getlocalvar("pebble_bounce_start");
    float seconds = 1.0;
    float ticksPerSecond = openborvariant("game_speed");

    if(start != NULL()) seconds = (now - start) * 1.0 / ticksPerSecond;
    int shaken = lastY != NULL() &&
        (shakeY - lastY >= 2 || lastY - shakeY >= 2 ||
         shakeX - lastX >= 2 || lastX - shakeX >= 2);
    if(shaken && seconds >= 0.48){
        setlocalvar("pebble_bounce_start", now);
        seconds = 0.0;
    }
    setlocalvar("pebble_shake_x", shakeX);
    setlocalvar("pebble_shake_y", shakeY);

    int cameraX = trunc(openborvariant("xpos"));
    int cameraY = trunc(openborvariant("ypos"));
    int screenWidth = openborvariant("hresolution");
    int layer = openborvariant("hole_z") + 1;
    int shadow = rgbcolor(48, 25, 34);
    int i;
    for(i = 0; i < 60; i++){
        // Keep the scatter fixed in world coordinates between impacts.
        int x = 14 + (i*173 + i*i*31) % 1172 - cameraX + shakeX;
        if(x < -8 || x > screenWidth + 8) continue;

        int depth = 368 + (i*67 + i*i*19) % 105;
        int y = depth - cameraY + shakeY;
        int shape = i%2 + 2*(depth > 423);
        float flight = (seconds - (i%7)*0.012) / (0.25 + (i%4)*0.032);
        int height = 0;
        int sideways = 0;
        if(flight > 0.0 && flight < 1.0 && i%5 != 0){
            float arc = 4.0 * flight * (1.0 - flight);
            height = trunc(arc * (5 + i%8));
            sideways = trunc(arc * ((i%5)-2));
        }

        void stone = getlocalvar("capricorn_pebble_" + shape);
        if(stone == NULL()){
            stone = loadsprite("data/bgs/temple10D-boss/interior-light/pebble-" + shape + ".png");
            if(stone == NULL()) continue;
            setlocalvar("capricorn_pebble_" + shape, stone);
        }

        drawbox(x+1, y+1, 5+shape, 1, layer, shadow, 6);
        drawsprite(stone, x+sideways, y-height-5, layer+1);
    }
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

void main()
{
    if(openborvariant("game_paused")) return;

    int now = openborvariant("elapsed_time");
    drawCapricornSun(now);
    drawCapricornPebbles(now);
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
    int shape;
    for(shape = 0; shape < 4; shape++){
        void stone = getlocalvar("capricorn_pebble_" + shape);
        if(stone != NULL()) free(stone);
    }
    int frame;
    for(frame = 0; frame < 16; frame++){
        void sprite = getlocalvar("capricorn_beam_" + frame);
        if(sprite != NULL()) free(sprite);
    }
}

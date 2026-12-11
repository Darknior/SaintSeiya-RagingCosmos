void drawGroundScatter(int now, int top, int bottom, int count, void directory, int shadow, void spritePrefix, float bounceScale, int followShake)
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

    changedrawmethod(NULL(), "reset", 1);
    int cameraX = trunc(openborvariant("xpos"));
    int cameraY = trunc(openborvariant("ypos"));
    int screenWidth = openborvariant("hresolution");
    int layer = openborvariant("hole_z") + 1;

    int i;
    for(i = 0; i < count; i++){
        // Keep the scatter fixed in world coordinates between impacts.
        int x = 14 + (i*173 + i*i*31) % 1172 - cameraX + shakeX * followShake;
        if(x < -11 || x > screenWidth + 11) continue;

        int depth = top + (i*67 + i*i*19) % (bottom-top);
        int y = depth - cameraY + shakeY * followShake;
        int near = depth > (top+bottom)/2;
        int shape = (i+trunc(i/11))%4 + 4*near;
        float flight = (seconds - (i%7)*0.012) / (0.25 + (i%4)*0.032);
        int height = 0;
        int sideways = 0;
        if(flight > 0.0 && flight < 1.0 && i%5 != 0){
            float arc = 4.0 * flight * (1.0 - flight);
            height = trunc(arc * (5 + i%8) * bounceScale);
            sideways = trunc(arc * ((i%5)-2));
        }

        void stone = getlocalvar("ground_pebble_" + shape);
        if(stone == NULL()){
            stone = loadsprite(directory + "/" + spritePrefix + shape + ".png");
            if(stone == NULL()) continue;
            setlocalvar("ground_pebble_" + shape, stone);
        }

        drawbox(x-2-near, y+1, 5+2*near, 1, layer, shadow, 6);
        drawsprite(stone, x-5+sideways, y-height-7, layer+1);
    }
}

void drawGroundPebbles(int now, int top, int bottom, int count, void directory, int shadow)
{
    drawGroundScatter(now, top, bottom, count, directory, shadow, "pebble-", 1.0, 1);
}

void freeGroundPebbles()
{
    int shape;
    for(shape = 0; shape < 8; shape++){
        void stone = getlocalvar("ground_pebble_" + shape);
        if(stone != NULL()) free(stone);
    }
}

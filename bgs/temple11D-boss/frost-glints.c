#import "data/scripts/library/floor_reflections.c"
void drawAquariusFrostGlint(int x, int y, int layer, int phase)
{
    if(phase >= 7) return;
    int light = phase;
    if(light > 3) light = 6 - light;
    if(light >= 2){
        int edge = rgbcolor(67 + 20*light, 135 + 18*light, 221);
        drawbox(x - 1, y, 3, 1, layer, edge);
        drawbox(x, y - 1, 1, 3, layer, edge);
    }
    drawbox(x, y, 1, 1, layer + 1, rgbcolor(98 + 40*light, 155 + 29*light, 220 + 11*light));
}

void drawAquariusStarGlint(int x, int y, int layer, int phase)
{
    if(phase >= 9) return;
    int light = phase;
    if(light > 4) light = 8 - light;
    if(light >= 3){
        int edge = rgbcolor(85, 123, 194);
        drawbox(x - 1, y, 3, 1, layer, edge);
        drawbox(x, y - 1, 1, 3, layer, edge);
    }
    drawbox(x, y, 1, 1, layer + 1, rgbcolor(122 + 30*light, 150 + 24*light, 212 + 10*light));
}

void floatingIce(int id, int x, int y, int layer, float t, float phase)
{
    void ice = getlocalvar("skyIce"+id);
    if(ice == NULL()){
        ice = loadsprite("data/bgs/temple11D-boss/frost-star"+id+".png");
        if(ice == NULL()) return;
        setlocalvar("skyIce"+id, ice);
    }
    float fade = 1.0;
    if(t < 2) fade = t/2.0;
    if(t > 12) fade = (15.0-t)/3.0;
    int light = trunc(fade*(166+30*sin(t*1.7+phase)));
    changedrawmethod(NULL(), "enabled", 1);
    changedrawmethod(NULL(), "alpha", 1);
    changedrawmethod(NULL(), "channelr", light);
    changedrawmethod(NULL(), "channelg", light);
    changedrawmethod(NULL(), "channelb", light);
    // Wind carries the flakes left, with brief reversals as they sway.
    float drift = (21.0 + phase*2.0)*t;
    float sway = 40*sin(t*0.94+phase) + 10*sin(t*1.52+phase*2);
    drawsprite(ice, x+trunc(sway-drift), y+trunc(6*sin(t*1.13+phase)), layer);
    changedrawmethod(NULL(), "reset", 1);
}

void main()
{
    if(openborvariant("game_paused")) return;
    drawFloorReflections();

    int tick = trunc(openborvariant("elapsed_time") * 12.0 / openborvariant("game_speed"));
    int x = trunc(-openborvariant("xpos") + openborvariant("gfx_x_offset"));
    int y = trunc(-openborvariant("ypos") + openborvariant("gfx_y_offset"));
    int skyLayer = openborvariant("panel_z") - 2;
    int frostLayer = openborvariant("panel_z") + 1;
    changedrawmethod(NULL(), "reset", 1);

    float t = openborvariant("elapsed_time") * 1.0 / openborvariant("game_speed");
    if(t < 15){
        int iceLayer = openborvariant("PLAYER_MAX_Z") + 1500;
        // Stagger the two groups across the full height of the screen.
        floatingIce(0, 170, trunc(52*t)+15, iceLayer, t, 0.0);
        floatingIce(1, 347, trunc(51*t)-155, iceLayer, t, 0.8);
        floatingIce(2, 519, trunc(53*t)-42, iceLayer, t, 1.4);
        floatingIce(1, 699, trunc(52*t)-113, iceLayer, t, 2.0);
        floatingIce(0, 864, trunc(55*t)-19, iceLayer, t, 1.6);

        floatingIce(2, 227, trunc(49*t)-218, iceLayer, t, 1.1);
        floatingIce(0, 424, trunc(50*t)-342, iceLayer, t, 2.0);
        floatingIce(1, 609, trunc(48*t)-176, iceLayer, t, 2.4);
        floatingIce(2, 791, trunc(50*t)-282, iceLayer, t, 3.2);
        floatingIce(1, 961, trunc(49*t)-245, iceLayer, t, 4.1);
    }
    drawAquariusStarGlint(82, 173, skyLayer, (tick + 12) % 25);
    drawAquariusStarGlint(85, 173, skyLayer, (tick + 28) % 21);
    drawAquariusStarGlint(92, 143, skyLayer, (tick + 26) % 18);
    drawAquariusStarGlint(156, 144, skyLayer, (tick + 16) % 20);
    drawAquariusStarGlint(175, 143, skyLayer, (tick + 27) % 25);
    drawAquariusStarGlint(226, 133, skyLayer, (tick + 7) % 25);
    drawAquariusStarGlint(249, 164, skyLayer, (tick + 3) % 23);
    drawAquariusStarGlint(308, 160, skyLayer, (tick + 25) % 25);
    drawAquariusStarGlint(360, 167, skyLayer, (tick + 9) % 22);
    drawAquariusStarGlint(401, 135, skyLayer, (tick + 16) % 27);
    drawAquariusStarGlint(446, 156, skyLayer, (tick + 12) % 29);
    drawAquariusStarGlint(453, 169, skyLayer, (tick + 16) % 28);
    drawAquariusStarGlint(560, 163, skyLayer, (tick + 25) % 29);
    drawAquariusStarGlint(570, 153, skyLayer, (tick + 1) % 23);
    drawAquariusStarGlint(594, 149, skyLayer, (tick + 3) % 28);
    drawAquariusStarGlint(677, 139, skyLayer, (tick + 2) % 22);
    drawAquariusStarGlint(693, 186, skyLayer, (tick + 21) % 26);
    drawAquariusStarGlint(700, 182, skyLayer, (tick + 14) % 21);
    drawAquariusStarGlint(717, 175, skyLayer, (tick + 4) % 19);
    drawAquariusStarGlint(749, 179, skyLayer, (tick + 9) % 27);

    drawAquariusFrostGlint(70 + x, 164 + y, frostLayer, (tick + 21) % 22);
    drawAquariusFrostGlint(65 + x, 271 + y, frostLayer, (tick + 17) % 21);
    drawAquariusFrostGlint(65 + x, 340 + y, frostLayer, (tick + 28) % 18);
    drawAquariusFrostGlint(195 + x, 181 + y, frostLayer, (tick + 19) % 25);
    drawAquariusFrostGlint(191 + x, 278 + y, frostLayer, (tick + 0) % 26);
    drawAquariusFrostGlint(202 + x, 340 + y, frostLayer, (tick + 20) % 29);
    drawAquariusFrostGlint(354 + x, 180 + y, frostLayer, (tick + 16) % 22);
    drawAquariusFrostGlint(352 + x, 277 + y, frostLayer, (tick + 24) % 27);
    drawAquariusFrostGlint(315 + x, 338 + y, frostLayer, (tick + 1) % 22);
    drawAquariusFrostGlint(503 + x, 188 + y, frostLayer, (tick + 7) % 29);
    drawAquariusFrostGlint(502 + x, 276 + y, frostLayer, (tick + 4) % 20);
    drawAquariusFrostGlint(471 + x, 338 + y, frostLayer, (tick + 24) % 25);
    drawAquariusFrostGlint(610 + x, 210 + y, frostLayer, (tick + 26) % 18);
    drawAquariusFrostGlint(609 + x, 265 + y, frostLayer, (tick + 30) % 25);
    drawAquariusFrostGlint(623 + x, 338 + y, frostLayer, (tick + 11) % 26);
    drawAquariusFrostGlint(733 + x, 200 + y, frostLayer, (tick + 30) % 20);
    drawAquariusFrostGlint(735 + x, 277 + y, frostLayer, (tick + 21) % 19);
    drawAquariusFrostGlint(730 + x, 339 + y, frostLayer, (tick + 21) % 23);
    drawAquariusFrostGlint(876 + x, 201 + y, frostLayer, (tick + 26) % 27);
    drawAquariusFrostGlint(871 + x, 269 + y, frostLayer, (tick + 2) % 28);
    drawAquariusFrostGlint(872 + x, 335 + y, frostLayer, (tick + 11) % 27);
    drawAquariusFrostGlint(1013 + x, 185 + y, frostLayer, (tick + 21) % 27);
    drawAquariusFrostGlint(1010 + x, 269 + y, frostLayer, (tick + 1) % 28);
    drawAquariusFrostGlint(1056 + x, 349 + y, frostLayer, (tick + 19) % 23);
    drawAquariusFrostGlint(1139 + x, 163 + y, frostLayer, (tick + 27) % 21);
    drawAquariusFrostGlint(1129 + x, 268 + y, frostLayer, (tick + 6) % 19);
    drawAquariusFrostGlint(1136 + x, 339 + y, frostLayer, (tick + 3) % 25);

    drawAquariusFrostGlint(25 + x, 376 + y, frostLayer, (tick + 30) % 19);
    drawAquariusFrostGlint(52 + x, 431 + y, frostLayer, (tick + 1) % 26);
    drawAquariusFrostGlint(35 + x, 436 + y, frostLayer, (tick + 9) % 25);
    drawAquariusFrostGlint(191 + x, 364 + y, frostLayer, (tick + 23) % 23);
    drawAquariusFrostGlint(184 + x, 412 + y, frostLayer, (tick + 9) % 27);
    drawAquariusFrostGlint(150 + x, 437 + y, frostLayer, (tick + 30) % 18);
    drawAquariusFrostGlint(219 + x, 385 + y, frostLayer, (tick + 26) % 27);
    drawAquariusFrostGlint(211 + x, 404 + y, frostLayer, (tick + 14) % 19);
    drawAquariusFrostGlint(230 + x, 469 + y, frostLayer, (tick + 22) % 25);
    drawAquariusFrostGlint(351 + x, 387 + y, frostLayer, (tick + 26) % 28);
    drawAquariusFrostGlint(349 + x, 395 + y, frostLayer, (tick + 21) % 23);
    drawAquariusFrostGlint(348 + x, 437 + y, frostLayer, (tick + 29) % 22);
    drawAquariusFrostGlint(490 + x, 365 + y, frostLayer, (tick + 9) % 25);
    drawAquariusFrostGlint(492 + x, 412 + y, frostLayer, (tick + 18) % 26);
    drawAquariusFrostGlint(463 + x, 438 + y, frostLayer, (tick + 7) % 27);
    drawAquariusFrostGlint(525 + x, 382 + y, frostLayer, (tick + 0) % 24);
    drawAquariusFrostGlint(522 + x, 405 + y, frostLayer, (tick + 23) % 20);
    drawAquariusFrostGlint(536 + x, 472 + y, frostLayer, (tick + 23) % 23);
    drawAquariusFrostGlint(623 + x, 384 + y, frostLayer, (tick + 0) % 18);
    drawAquariusFrostGlint(625 + x, 401 + y, frostLayer, (tick + 5) % 26);
    drawAquariusFrostGlint(625 + x, 437 + y, frostLayer, (tick + 16) % 29);
    drawAquariusFrostGlint(740 + x, 379 + y, frostLayer, (tick + 11) % 19);
    drawAquariusFrostGlint(742 + x, 411 + y, frostLayer, (tick + 16) % 23);
    drawAquariusFrostGlint(764 + x, 473 + y, frostLayer, (tick + 18) % 19);
    drawAquariusFrostGlint(877 + x, 380 + y, frostLayer, (tick + 2) % 25);
    drawAquariusFrostGlint(835 + x, 418 + y, frostLayer, (tick + 7) % 26);
    drawAquariusFrostGlint(819 + x, 460 + y, frostLayer, (tick + 12) % 18);
    drawAquariusFrostGlint(986 + x, 372 + y, frostLayer, (tick + 20) % 29);
    drawAquariusFrostGlint(983 + x, 404 + y, frostLayer, (tick + 1) % 28);
    drawAquariusFrostGlint(971 + x, 474 + y, frostLayer, (tick + 2) % 24);
    drawAquariusFrostGlint(1011 + x, 363 + y, frostLayer, (tick + 21) % 25);
    drawAquariusFrostGlint(1083 + x, 421 + y, frostLayer, (tick + 13) % 23);
    drawAquariusFrostGlint(1063 + x, 475 + y, frostLayer, (tick + 6) % 25);
    drawAquariusFrostGlint(1141 + x, 389 + y, frostLayer, (tick + 10) % 26);
    drawAquariusFrostGlint(1119 + x, 429 + y, frostLayer, (tick + 29) % 23);
    drawAquariusFrostGlint(1189 + x, 439 + y, frostLayer, (tick + 6) % 23);
}

void ondestroy()
{
    int i;
    for(i=0; i<3; i++){
        void ice = getlocalvar("skyIce"+i);
        if(ice != NULL()) free(ice);
    }
    freeFloorReflections();
}

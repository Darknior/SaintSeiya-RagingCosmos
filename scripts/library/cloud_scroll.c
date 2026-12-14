// Each layer has the original image and three quarter-pixel phases.
void scrollCloudLayer(void type, int first, int width, int origin, float distance)
{
    float position = distance - origin;
    int quarter = trunc(position * 4.0);
    if(position * 4.0 < quarter)quarter--;
    int phase = (quarter % 4 + 4) % 4;
    int pixel = (quarter - phase) / 4;
    if(width > 0)pixel = (pixel % width + width) % width;

    int index;
    for(index = 0; index < 4; index++){
        changelayerproperty(type, first + index, "enabled", index == phase);
    }
    changelayerproperty(type, first + phase, "xoffset", -pixel);
}

void scrollLevelClouds()
{
    if(!openborvariant("in_level") || openborvariant("game_paused"))return;
    void levelName = get_level_property(NULL(), openborconstant("LEVEL_PROPERTY_NAME"));
    int now = openborvariant("elapsed_time");
    int previous = getlocalvar("cloud_scroll_previous");
    if(getlocalvar("cloud_scroll_level") != levelName || previous == NULL() || now < previous){
        setlocalvar("cloud_scroll_level", levelName);
        setlocalvar("cloud_scroll_start", now);
    }
    setlocalvar("cloud_scroll_previous", now);
    int ticks = now - getlocalvar("cloud_scroll_start");
    float camera = openborvariant("xpos");

    if (levelName == "data/levels/temple0.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("fglayer", 0, 900, 0, (camera + travel * 0.0) * 0.2);
        scrollCloudLayer("fglayer", 4, 900, 0, (camera + travel * 2.0) * 0.3);
        scrollCloudLayer("fglayer", 10, 2000, 0, (camera + travel * 2.0) * 0.3);
        scrollCloudLayer("fglayer", 14, 1380, 0, (camera + travel) * 1.4);
    } else
    if (levelName == "data/levels/temple1.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("bglayer", 1, 900, 0, (camera + travel * 2.1) * 0.1);
        scrollCloudLayer("generic", 1, 900, 0, (camera + travel * 0.784) * 0.7);
    } else
    if (levelName == "data/levels/temple10A-road.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("fglayer", 0, 900, 0, (camera + travel * 2.0) * 0.4);
        scrollCloudLayer("fglayer", 4, 1380, 0, (camera + travel * 1.0) * 1.45);
    } else
    if (levelName == "data/levels/temple10B-midboss.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("fglayer", 0, 900, 0, (camera + travel * 2.0) * 0.4);
        scrollCloudLayer("fglayer", 4, 1380, 0, (camera + travel * 1.0) * 1.45);
    } else
    if (levelName == "data/levels/temple10C-road.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("fglayer", 0, 900, 0, (camera + travel * 2.0) * 0.4);
        scrollCloudLayer("fglayer", 4, 1380, 0, (camera + travel * 1.0) * 1.45);
    } else
    if (levelName == "data/levels/temple10D-boss.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("bglayer", 0, 900, 0, (camera + travel * 0.8) * 0.12);
        scrollCloudLayer("bglayer", 4, 900, 0, (camera + travel * 1.8) * 0.14);
    } else
    if (levelName == "data/levels/temple11B-midboss.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("bglayer", 0, 900, 0, (camera + travel * 0.4) * 0.6);
        scrollCloudLayer("fglayer", 0, 900, 0, (camera + travel * 2.0) * 0.6);
        scrollCloudLayer("fglayer", 4, 1380, 0, (camera + travel * 1.0) * 1.4);
    } else
    if (levelName == "data/levels/temple11D-boss.txt"){
        float travel = ticks * 4.0 / 30.0 * -1.0;
        scrollCloudLayer("bglayer", 1, 1200, -1200, (camera + travel * 1.4) * 0.12);
        scrollCloudLayer("bglayer", 5, 1200, -1200, (camera + travel * 2.1) * 0.25);
    } else
    if (levelName == "data/levels/temple12A-road.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("bglayer", 0, 900, 0, (camera + travel * 1.0) * 0.25);
        scrollCloudLayer("fglayer", 0, 900, 0, (camera + travel * 2.0) * 0.4);
        scrollCloudLayer("fglayer", 4, 1380, 0, (camera + travel * 1.0) * 1.4);
    } else
    if (levelName == "data/levels/temple12B-midboss.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("bglayer", 0, 900, 0, (camera + travel * 1.0) * 0.25);
        scrollCloudLayer("fglayer", 0, 900, 0, (camera + travel * 2.0) * 0.4);
        scrollCloudLayer("fglayer", 4, 1380, 0, (camera + travel * 1.0) * 1.4);
    } else
    if (levelName == "data/levels/temple12C-road.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("bglayer", 0, 900, 0, (camera + travel * 1.0) * 0.25);
        scrollCloudLayer("fglayer", 0, 900, 0, (camera + travel * 2.0) * 0.4);
        scrollCloudLayer("fglayer", 4, 1380, 0, (camera + travel * 1.0) * 1.4);
    } else
    if (levelName == "data/levels/temple12D-boss.txt"){
        float travel = ticks * 4.0 / 30.0 * -1.0;
        scrollCloudLayer("bglayer", 0, 1200, 0, (camera + travel * 0.665) * 1.0);
    } else
    if (levelName == "data/levels/temple13A-road.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("fglayer", 2, 900, 0, (camera + travel * 2.0) * 0.4);
    } else
    if (levelName == "data/levels/temple13B-midboss.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("fglayer", 2, 900, 0, (camera + travel * 2.0) * 0.4);
    } else
    if (levelName == "data/levels/temple13C-road.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("bglayer", 0, 900, 0, (camera + travel * 1.0) * 0.25);
        scrollCloudLayer("fglayer", 0, 900, 0, (camera + travel * 2.0) * 0.4);
        scrollCloudLayer("fglayer", 4, 1380, 0, (camera + travel * 1.0) * 1.4);
    } else
    if (levelName == "data/levels/temple2A-prototype.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("bglayer", 0, 5000, 0, (camera + travel * 1.0) * 0.25);
        scrollCloudLayer("fglayer", 15, 5000, 0, (camera + travel * 2.0) * 0.4);
    } else
    if (levelName == "data/levels/temple2B-midboss.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("bglayer", 0, 900, 0, (camera + travel * 0.5) * 0.6);
        scrollCloudLayer("fglayer", 0, 1380, 0, (camera + travel * 1.0) * 1.7);
        scrollCloudLayer("fglayer", 4, 900, 0, (camera + travel * 2.0) * 0.6);
    } else
    if (levelName == "data/levels/temple2C-road.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("bglayer", 0, 1380, 0, (camera + travel * 1.1) * 0.25);
    } else
    if (levelName == "data/levels/temple2D-boss.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("bglayer", 0, 900, 0, (camera + travel * 0.9) * 0.35);
        scrollCloudLayer("fglayer", 0, 1380, 0, (camera + travel * 0.5) * 1.0);
        scrollCloudLayer("fglayer", 4, 1380, 0, (camera + travel * 1.1) * 1.0);
    } else
    if (levelName == "data/levels/temple3A-road.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("bglayer", 0, 900, 0, (camera + travel * 1.0) * 0.25);
        scrollCloudLayer("fglayer", 2, 900, 0, (camera + travel * 2.0) * 0.4);
        scrollCloudLayer("fglayer", 6, 1380, 0, (camera + travel * 1.0) * 1.4);
    } else
    if (levelName == "data/levels/temple3B-midboss.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("bglayer", 0, 900, 0, (camera + travel * 0.5) * 0.6);
        scrollCloudLayer("fglayer", 0, 1380, 0, (camera + travel * 1.0) * 1.7);
        scrollCloudLayer("fglayer", 4, 900, 0, (camera + travel * 2.0) * 0.6);
    } else
    if (levelName == "data/levels/temple3C-road.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("bglayer", 0, 900, 0, (camera + travel * 0.5) * 0.6);
        scrollCloudLayer("fglayer", 0, 900, 0, (camera + travel * 2.0) * 0.6);
        scrollCloudLayer("fglayer", 4, 1380, 0, (camera + travel * 1.0) * 1.4);
    } else
    if (levelName == "data/levels/temple4A-road.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("bglayer", 0, 900, 0, (camera + travel * 0.4) * 0.6);
        scrollCloudLayer("fglayer", 0, 900, 0, (camera + travel * 2.0) * 0.6);
        scrollCloudLayer("fglayer", 4, 1380, 0, (camera + travel * 1.0) * 1.4);
    } else
    if (levelName == "data/levels/temple4C-road.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("bglayer", 0, 900, 0, (camera + travel * 1.0) * 0.3);
        scrollCloudLayer("fglayer", 1, 900, 0, (camera + travel * 2.0) * 0.4);
    } else
    if (levelName == "data/levels/temple4D-boss.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("bglayer", 0, 900, 0, (camera + travel * 1.0) * 0.3);
        scrollCloudLayer("fglayer", 1, 900, 0, (camera + travel * 2.0) * 0.4);
    } else
    if (levelName == "data/levels/temple5A-road.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("bglayer", 0, 900, 0, (camera + travel * 0.4) * 0.6);
        scrollCloudLayer("fglayer", 0, 900, 0, (camera + travel * 2.0) * 0.6);
        scrollCloudLayer("fglayer", 4, 1380, 0, (camera + travel * 1.0) * 1.4);
    } else
    if (levelName == "data/levels/temple5B-midboss.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("bglayer", 0, 900, 0, (camera + travel * 0.5) * 0.6);
        scrollCloudLayer("fglayer", 0, 1380, 0, (camera + travel * 1.0) * 1.7);
        scrollCloudLayer("fglayer", 4, 900, 0, (camera + travel * 2.0) * 0.6);
    } else
    if (levelName == "data/levels/temple5C-road.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("bglayer", 0, 900, 0, (camera + travel * 0.4) * 0.6);
        scrollCloudLayer("fglayer", 0, 900, 0, (camera + travel * 2.0) * 0.6);
        scrollCloudLayer("fglayer", 4, 1380, 0, (camera + travel * 1.0) * 1.4);
    } else
    if (levelName == "data/levels/temple6A-road.txt"){
        float travel = ticks * 4.0 / 30.0 * 0.0;
        scrollCloudLayer("fglayer", 0, 1380, 0, (camera + travel * 2.0) * 0.6);
    } else
    if (levelName == "data/levels/temple6B-midboss.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("bglayer", 1, 900, 0, (camera + travel * 0.4) * 0.95);
        scrollCloudLayer("fglayer", 0, 1600, 0, (camera + travel * 1.0) * 1.4);
    } else
    if (levelName == "data/levels/temple6C-road.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("fglayer", 0, 900, 0, (camera + travel * 2.0) * 0.6);
    } else
    if (levelName == "data/levels/temple7A-road.txt"){
        float travel = ticks * 4.0 / 30.0 * 0.0;
        scrollCloudLayer("fglayer", 2, 900, 0, (camera + travel * 2.0) * 0.2);
        scrollCloudLayer("fglayer", 6, 1380, 0, (camera + travel * 1.0) * 1.7);
    } else
    if (levelName == "data/levels/temple8A-road.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("fglayer", 0, 1380, 0, (camera + travel * 2.0) * 0.6);
    } else
    if (levelName == "data/levels/temple8B-midboss.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("fglayer", 0, 1380, 0, (camera + travel * 2.0) * 0.6);
    } else
    if (levelName == "data/levels/temple8C-road.txt"){
        float travel = ticks * 4.0 / 30.0 * 1.0;
        scrollCloudLayer("bglayer", 0, 900, 0, (camera + travel * 0.4) * 0.6);
        scrollCloudLayer("fglayer", 0, 900, 0, (camera + travel * 2.0) * 0.6);
        scrollCloudLayer("fglayer", 4, 1380, 0, (camera + travel * 1.0) * 1.4);
    }
}

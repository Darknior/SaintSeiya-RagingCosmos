#import "data/bgs/temple2A-road/fauna/render.c"
void drawAriesBirds(int offset)
{
    float t = openborvariant("elapsed_time") * 1.0 / openborvariant("game_speed");
    int span = openborvariant("hresolution") + 360;
    int camera = trunc(openborvariant("xpos") * 0.26);
    int i;
    for(i = 0; i < 5; i++){
        int x = trunc(t * 43) + 360 + offset + i * 32;
        int y = 41 + i * 9;
        if(i >= 3){
            x = trunc(t * 34) + 855 + offset + (i - 3) * 40;
            y = 72 - (i - 3) * 11;
        }
        x = (x - camera + span) % span - 120;
        y += trunc(sin(t * 0.85 + i * 0.7) * 9);
        drawRoadAnimal("bird", (trunc(t * 11) + i * 2) % 6, x, y, -1001, 0);
    }
}


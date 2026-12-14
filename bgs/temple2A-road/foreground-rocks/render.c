void drawRoadRockGroup(int group, int start, int end, int frame, int camera, int dx, int y, int depth)
{
    int center = (start + end) / 2;
    int relativeCamera = camera + openborvariant("hresolution") / 2 - center;
    int drift = trunc(relativeCamera * -0.035);
    if(drift < -16)drift = -16;
    if(drift > 16)drift = 16;
    int x = start - camera + drift + dx;
    if(x >= openborvariant("hresolution") || x + end - start <= 0)return;

    void key = "roadrocks-" + group + "-" + frame;
    void sprite = getlocalvar(key);
    if(sprite == NULL()){
        sprite = loadsprite("data/bgs/temple2A-road/foreground-rocks/rocks-" + group + "-" + frame + ".png");
        setlocalvar(key,sprite);
    }
    if(sprite != NULL())drawsprite(sprite,x,y,depth);
}

void drawRoadRockGroups(int frame, int camera, int shakeX, int shakeY, int depth)
{
    int y = 260 + shakeY;
    drawRoadRockGroup(1,184,1699,frame,camera,shakeX,y,depth);
    drawRoadRockGroup(2,1888,2945,(frame+2)%6,camera,shakeX,y,depth);
    drawRoadRockGroup(3,3417,5869,(frame+4)%6,camera,shakeX,y,depth);
    drawRoadRockGroup(4,7750,8985,(frame+1)%6,camera,shakeX,y,depth);
}

void freeRoadRockGroups()
{
    int group;
    int frame;
    for(group=1;group<=4;group++){
        for(frame=0;frame<6;frame++){
            void sprite = getlocalvar("roadrocks-" + group + "-" + frame);
            if(sprite != NULL())free(sprite);
        }
    }
}

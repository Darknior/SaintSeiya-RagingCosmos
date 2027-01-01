#import "data/bgs/temple2A-road/fauna/render.c"

void drawLeap(int age,int tx,int tz,int depth,int kind)
{
    int left=tx<432;
    int pose=0;
    int zoom=768;
    int px=left ? 144 : 720;
    int py=610;
    int layer=openborvariant("PLAYER_MAX_Z")+900;
    if(age<240)py+=trunc(215*(240-age)/240.0);
    if(age>=450 && age<1170){
        pose=1;
        float p=(age-450)/720.0;
        zoom=trunc(256+512*(1-p)*(1-p));
        px+=trunc((tx-px)*p);
        py=trunc(610+(tz-610)*p-132*4*p*(1-p));
    }
    if(age>=1170){
        pose=2;
        zoom=kind ? 200 : 192; // Match helmet and shoulder proportions to idle.
        px=tx;
        py=tz;
        layer=depth;
    }
    if(age>=900){
        int radius=age<1170 ? 9+(age-900)/16 : 26;
        drawbox(tx-radius,tz-2,radius*2,4,depth-1,rgbcolor(18,9,24),6);
    }
    int feet=kind ? 131 : 132;
    if(pose!=1)feet=kind ? (pose==0 ? 152 : 145) : 143;
    int half=trunc(80*zoom/256);
    int id=kind+pose;
    void key="leapSprite"+id;
    void art=getlocalvar(key);
    if(art==NULL()){
        art=loadsprite("data/bgs/temple11B-midboss/guard"+id+".png");
        if(art==NULL())return;
        setlocalvar(key,art);
    }
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"scalex",zoom);
    changedrawmethod(NULL(),"scaley",zoom);
    changedrawmethod(NULL(),"flipx",!left);
    drawsprite(art,left ? px-half : px+half,py-trunc(feet*zoom/256),layer);
    changedrawmethod(NULL(),"reset",1);
}

// All positions use the same camera and quake offsets as the route.
void encounterSprite(int id,int x,int y,int depth,int flip,int scale,int alpha)
{
    void key="campArt"+id;
    void art=getlocalvar(key);
    if(art==NULL()){
        void path="data/bgs/temple3-0-road/guard"+id+".png";
        if(id==6)path="data/bgs/temple3-0-road/hearth.png";
        if(id>=7 && id<15)path="data/bgs/temple5D-boss/torch-halos/fire-"+(id-7)+".png";
        if(id>=15 && id<27)path="data/bgs/temple5D-boss/torch-halos/halo-"+(id-15)+".png";
        if(id>=27)path="data/bgs/temple3-0-road/guard"+(id-21)+".png";
        art=loadsprite(path);
        if(art==NULL())return;
        setlocalvar(key,art);
    }
    changedrawmethod(NULL(),"reset",1);
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"scalex",scale);
    changedrawmethod(NULL(),"scaley",scale);
    changedrawmethod(NULL(),"flipx",flip);
    if(alpha)changedrawmethod(NULL(),"alpha",1);
    drawsprite(art,x,y,depth);
    changedrawmethod(NULL(),"reset",1);
}

void gemHearth(int ms,int cx,int cy)
{
    int x=4460-cx;
    if(x< -110 || x>974)return;
    int y=1992-cy;
    encounterSprite(6,x-45,y-19,1991,0,256,0);
    encounterSprite(15+(ms/62)%12,x-90,y-104,1992,0,256,1);
    encounterSprite(7+(ms/147)%8,x-22,y-45,1993,0,185,1);
    encounterSprite(7+(ms/137+3)%8,x-5,y-37,1994,0,153,1);
    encounterSprite(7+(ms/156+5)%8,x-11,y-60,1995,0,243,1);
    int k;
    for(k=0;k<6;k++){
        int age=(ms+k*161)%970;
        int sx=x+trunc(sin(age*0.009+k)*7)+k*3-8;
        drawbox(sx,y-9-age/14,1,2,1996,rgbcolor(255,176-age/9,32),1);
    }
}

void gemAmbush(int scene,int gold,int age,int ms,int tx,int ty,int depth,int cx,int cy)
{
    int kneel=27+gold;
    int flip=scene==3 ? gold : tx>432;
    if(scene==2){
        if(age>=440)return;
        drawbox(tx-35,ty-3,70,5,depth-1,rgbcolor(27,14,32),6);
        if(age<180){
            int bob=trunc(1.7*sin(ms*0.004+gold*2));
            encounterSprite(gold*3,tx+(gold ? 56 : -56),ty-128+bob,depth,gold,256,0);
        }else encounterSprite(kneel,tx+(flip ? 110 : -110),ty-184,depth,flip,256,0);
        return;
    }
    if(age<0 || age>=1780)return;
    int rockX=(gold ? 9100 : 8885)-cx;
    int rockY=(gold ? 1048 : 1053)-cy;
    if(age<850){
        int pose=1+gold*3+(age/212)%2;
        int lift=trunc(age*102.0/850)+trunc(3*sin(age*0.0296));
        encounterSprite(pose,rockX-45,rockY+4-lift,openborvariant("panel_z")-1,0,206,0);
    }else if(age<1030){
        encounterSprite(kneel,rockX+88,rockY-147,depth,1,205,0);
    }else if(age<1600){
        float p=(age-1030)/570.0;
        int px=rockX+trunc((tx-rockX)*p);
        int py=rockY+trunc((ty-rockY)*p-300*p*(1-p));
        int size=205+trunc(51*p);
        int left=tx<rockX;
        int dx=trunc(110*size/256.0);
        encounterSprite(29+gold,px+(left ? dx : -dx),py-trunc(184*size/256.0),depth,left,size,0);
    }else encounterSprite(kneel,tx+(flip ? 110 : -110),ty-184,depth,flip,256,0);
    if(age>1350)drawbox(tx-23,ty-2,46,4,depth-1,rgbcolor(22,12,30),6);
}

void drawGemEntrances()
{
    int ms=trunc(openborvariant("elapsed_time")*1000.0/openborvariant("game_speed"));
    int cx=trunc(openborvariant("xpos"))-openborvariant("gfx_x_offset");
    int cy=trunc(openborvariant("ypos"))-openborvariant("gfx_y_offset");
    gemHearth(ms,cx,cy);
    int j;
    for(j=0;j<openborvariant("ent_max");j++){
        void guard=getentity(j);
        if(guard==NULL() || getentityproperty(guard,"type")!=openborconstant("TYPE_ENEMY"))continue;
        void start=getentityvar(guard,"leapStart");
        int scene=getentityvar(guard,"entryScene");
        if(scene>=2){
            if(!getentityvar(guard,"landed")){
                int z=trunc(getentityvar(guard,"entryZ"));
                gemAmbush(scene,getentityvar(guard,"goldGuard"),start==NULL() ? -1 : ms-start,ms,trunc(getentityvar(guard,"entryX"))-cx,z-cy,z,cx,cy);
            }
            continue;
        }
        if(start==NULL() || ms<start || ms-start>=1550)continue;
        int depth=trunc(getentityproperty(guard,"z"));
        int tx=trunc(getentityproperty(guard,"x")-openborvariant("xpos"))+openborvariant("gfx_x_offset");
        int tz=depth-trunc(openborvariant("ypos"))+openborvariant("gfx_y_offset");
        drawLeap(ms-start,tx,tz,depth,getentityvar(guard,"leapArt")-1);
    }
}

void geminiBirds()
{
    float t=openborvariant("elapsed_time")*1.0/openborvariant("game_speed");
    int camera=trunc(openborvariant("xpos")*0.26);
    int depth=openborvariant("panel_z")-1;
    int i;
    for(i=0;i<5;i++){
        int x=trunc(t*43)+257-i*33;
        int y=32+i*9;
        if(i>=3){
            x=trunc(t*34)+811-(i-3)*45;
            y=59-(i-3)*13;
        }
        x=(x-camera)%1224;
        if(x<0)x+=1224;
        y+=trunc(sin(t*0.85+i*0.7)*9);
        drawRoadAnimal("bird",(trunc(t*11)+i*2)%6,x-120,y,depth,0);
    }
}

void gemOpeningFlare()
{
    int now = openborvariant("elapsed_time");
    int speed = openborvariant("game_speed");
    float seconds = now * 1.0 / speed;
    // Hold through the stage fade-in, then ease the light down to zero.
    if(seconds >= 9.0)return;
    float fade = 1.0;
    if(seconds > 3.5)fade = (9.0-seconds)/5.5;
    fade = fade*fade*(3.0-2.0*fade);

    void flare = getlocalvar("gemFlare");
    if(flare == NULL()){
        flare = loadsprite("data/bgs/temple2A-road/sunlights.png");
        if(flare == NULL())return;
        setlocalvar("gemFlare", flare);
    }

    int light = trunc(fade*255);
    if(light <= 0)return;
    changedrawmethod(NULL(), "reset", 1);
    changedrawmethod(NULL(), "enabled", 1);
    changedrawmethod(NULL(), "alpha", 1);
    changedrawmethod(NULL(), "scalex", 280);
    changedrawmethod(NULL(), "scaley", 280);
    changedrawmethod(NULL(), "tintmode", 2);
    changedrawmethod(NULL(), "tintcolor", rgbcolor(light, light, light));
    drawsprite(flare, -47, -61,
               openborvariant("PLAYER_MAX_Z")+1500);
    changedrawmethod(NULL(), "reset", 1);
}

// Project the moving cloud banks across the path and the fighters.
void gemCloudShade()
{
    void shade=getlocalvar("gemShade");
    if(shade==NULL()){
        shade=loadsprite("data/bgs/temple3-0-road/cloud-shade.png");
        if(shade==NULL())return;
        setlocalvar("gemShade",shade);
    }
    // Same wind as the near clouds, with a larger footprint on the ground.
    float wind=openborvariant("elapsed_time")*4.0/30.0*0.55;
    int x=trunc(openborvariant("xpos")+wind*1536.0/900+365)%1536;
    int depth=openborvariant("PLAYER_MAX_Z")+1200;
    changedrawmethod(NULL(),"reset",1);
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"alpha",2);
    drawsprite(shade,-x,130,depth);
    if(x>672)drawsprite(shade,1536-x,130,depth);
    changedrawmethod(NULL(),"reset",1);
}

// The constellation stays in screen space as the camera climbs.
void main()
{
    geminiBirds();
    drawGemEntrances();
    if(!getglobalvar("special_covers_scenery")){
        gemCloudShade();
        gemOpeningFlare();
    }
    void icon=getlocalvar("gemIcon");
    if(icon==NULL()){
        icon=loadsprite("data/chars/misc/timer/horloge-constellations/gemeau.png");
        if(icon==NULL())return;
        setlocalvar("gemIcon",icon);
    }
    changedrawmethod(NULL(),"reset",1);
    drawsprite(icon,415,76,999999);
}

void ondestroy()
{
    void shade=getlocalvar("gemShade");
    if(shade!=NULL())free(shade);
    void flare=getlocalvar("gemFlare");
    if(flare!=NULL())free(flare);
    int j;
    for(j=0;j<6;j++){
        void art=getlocalvar("leapSprite"+j);
        if(art!=NULL())free(art);
    }
    for(j=0;j<31;j++){
        void sprite=getlocalvar("campArt"+j);
        if(sprite!=NULL())free(sprite);
    }
    freeRoadFaunaKind("bird");
    void icon=getlocalvar("gemIcon");
    if(icon!=NULL())free(icon);
}


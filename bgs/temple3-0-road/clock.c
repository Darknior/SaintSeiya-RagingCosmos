#import "data/bgs/temple2A-road/fauna/render.c"

void drawLeap(int age,int tx,int tz,int depth,int kind,void guard)
{
    int left=tx<432;
    int pose=0;
    int zoom=768;
    // Match the thicker entrance poses to the native combat sprites.
    int landingZoom=kind ? 256 : 192; // Staff guard kneels at its native combat scale.
    int px=left ? 144 : 720;
    int py=610;
    // Above all rock strips until contact, still below the HUD and cloud shade.
    int layer=openborvariant("PLAYER_MAX_Z")+900;
    if(age<240)py+=trunc(215*(240-age)/240.0);
    if(age>=450 && age<1170){
        pose=1;
        float p=(age-450)/720.0;
        zoom=trunc(landingZoom+(768-landingZoom)*(1-p)*(1-p));
        px+=trunc((tx-px)*p);
        py=trunc(610+(tz-610)*p-132*4*p*(1-p));
    }
    if(age>=1170){
        pose=2;
        zoom=landingZoom;
        px=tx;
        py=tz;
        layer=depth;
    }

    if(age>=1390){
        pose=3;
        zoom=256;
    }
    int id=pose;
    if(kind)id+=4;
    int feet=0;
    int width=0;
    void key="leapSprite"+id;
    void art=getlocalvar(key);
    if(id==0){
        feet=107; width=64;
        if(art==NULL())art=loadsprite("data/chars/guards3c/guard3c/entry-guard3c/ready.png");
    }
    if(id==1){
        feet=88; width=72;
        if(art==NULL())art=loadsprite("data/chars/guards3c/guard3c/entry-guard3c/jump.png");
    }
    if(id==2){
        feet=82; width=87;
        if(art==NULL())art=loadsprite("data/chars/guards3c/guard3c/entry-guard3c/land.png");
    }
    if(id==3){
        feet=122; width=74;
        if(art==NULL())art=loadsprite("data/chars/guards3c/guard3c/rc-guard0.png");
    }
    if(id==4){
        feet=111; width=104;
        if(art==NULL())art=loadsprite("data/chars/guards3c/staff3c/entry-staff3c/ready.png");
    }
    if(id==5){
        feet=92; width=108;
        if(art==NULL())art=loadsprite("data/chars/guards3c/staff3c/entry-staff3c/jump.png");
    }
    if(id==6){
        feet=86; width=101;
        if(art==NULL())art=loadsprite("data/chars/guards3c/staff3c/entry-staff3c/land.png");
    }
    if(id==7){
        feet=118; width=115;
        if(art==NULL())art=loadsprite("data/chars/guards3c/staff3c/rc-guard0.png");
    }
    if(art==NULL())return;
    if(getlocalvar(key)==NULL())setlocalvar(key,art);
    // Both idle poses use their exact native offsets, not the image midpoint.
    int half=trunc(width*zoom/512);
    if(id==3)half=30;
    if(id==7)half=44;
    // Project the current pose onto the ground, independent of the jump arc.
    if(age>=450){
        int floorY=tz;
        if(age<1170 && tz<365)floorY+=trunc((365-tz)*(1170-age)/720.0);
        if(floorY<py)floorY=py;
        int flatten=trunc(zoom*44/256);
        changedrawmethod(NULL(),"reset",1);
        changedrawmethod(NULL(),"enabled",1);
        changedrawmethod(NULL(),"fillcolor",rgbcolor(18,9,24));
        changedrawmethod(NULL(),"alpha",6);
        changedrawmethod(NULL(),"scalex",zoom);
        changedrawmethod(NULL(),"scaley",flatten);
        changedrawmethod(NULL(),"flipx",!left);
        changedrawmethod(NULL(),"flipy",1);
        drawsprite(art,left ? px-half : px+half,floorY+trunc(feet*flatten/256),depth-1);
    }
    changedrawmethod(NULL(),"reset",1);
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"alpha",0);
    changedrawmethod(NULL(),"scalex",zoom);
    changedrawmethod(NULL(),"scaley",zoom);
    changedrawmethod(NULL(),"flipx",!left);
    
    drawsprite(art,left ? px-half : px+half,py-trunc(feet*zoom/256),layer);
    changedrawmethod(NULL(),"reset",1);
}

void encounterSprite(int id,int x,int y,int depth,int flip,int scale,int alpha)
{
    void key="campArt"+id;
    void art=getlocalvar(key);
    if(art==NULL()){
        void path="data/bgs/temple3-0-road/guard"+id+".png";
        if(id==6)path="data/bgs/temple3-0-road/hearth.png";
        if(id>=7 && id<15)path="data/bgs/temple5D-boss/torch-halos/fire-"+(id-7)+".png";
        if(id>=15 && id<27)path="data/bgs/temple5D-boss/torch-halos/halo-"+(id-15)+".png";
        if(id>=31 && id<=33)path="data/bgs/temple3-0-road/camp-0-"+(id-31)+".png";
        else if(id>=34)path="data/bgs/temple3-0-road/camp-1-"+(id-34)+".png";
        else if(id>=27)path="data/bgs/temple3-0-road/guard"+(id-21)+".png";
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

void gemAmbush(int scene,int gold,int age,int ms,int tx,int ty,int depth,int cx,int cy,int facingRight)
{
    int kneel=27+gold;
    int flip=scene==3 ? !facingRight : tx>432;
    if(scene==2){
        if(age>=440)return;
        drawbox(tx-35,ty-3,70,5,depth-1,rgbcolor(27,14,32),6);
        // Camp only. Keep the seated pair facing the fire until they turn to fight.
        int phase=0;
        int bob=0;
        if(age<100)bob=trunc(1.7*sin(ms*0.004+gold*2));
        else if(age<260)phase=1;
        else phase=2;
        if(phase<2)flip=gold;
        encounterSprite(31+gold*3+phase,tx+(flip ? 56 : -56),ty-128+bob,depth,flip,256,0);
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
    if(age>=1600)drawbox(tx-23,ty-2,46,4,depth-1,rgbcolor(22,12,30),6);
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
                gemAmbush(scene,getentityvar(guard,"goldGuard"),start==NULL() ? -1 : ms-start,ms,trunc(getentityvar(guard,"entryX"))-cx,z-cy,z,cx,cy,getentityvar(guard,"faceRight"));
            }
            continue;
        }
        if(start==NULL() || ms<start || ms-start>=1550)continue;
        int depth=trunc(getentityproperty(guard,"z"));
        int tx=trunc(getentityproperty(guard,"x")-openborvariant("xpos"))+openborvariant("gfx_x_offset");
        int tz=depth-trunc(openborvariant("ypos"))+openborvariant("gfx_y_offset");
        drawLeap(ms-start,tx,tz,depth,getentityvar(guard,"leapArt")-1,guard);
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

// Project the moving cloud banks onto the near scenery and fighters.
void gemCloudShade()
{
    void shade=getlocalvar("gemShade");
    if(shade==NULL()){
        shade=loadsprite("data/bgs/temple3-0-road/cloud-shade-130.png");
        if(shade==NULL())return;
        setlocalvar("gemShade",shade);
    }
    // Anchor the shade to the same whole-pixel camera as the stonework.
    int cx=trunc(openborvariant("xpos"))-openborvariant("gfx_x_offset");
    int cy=trunc(openborvariant("ypos"))-openborvariant("gfx_y_offset");
    float wind=openborvariant("elapsed_time")*4.0/30.0*1.2375;
    int drift=trunc(wind*1536.0/900);
    void canvas=getlocalvar("gemShadeCanvas");
    if(canvas==NULL()){
        canvas=allocscreen(864,486);
        if(canvas==NULL())return;
        setlocalvar("gemShadeCanvas",canvas);
    }
    drawboxtoscreen(canvas,0,0,864,486,rgbcolor(255,255,255),0);
    int bank;
    changedrawmethod(NULL(),"reset",1);
    changedrawmethod(NULL(),"enabled",1);

    // Join the dense edges at the centre. Both outer edges fade to clear.
    for(bank=0;bank<5;bank++){
        int seam=2878-bank*720-cy;
        if(seam<=-360 || seam>=846)continue;
        int x=(cx+drift+365+bank*587)%1536;
        if(seam>0){
            changedrawmethod(NULL(),"flipy",0);
            drawspritetoscreen(shade,canvas,-x,seam-360);
            if(x>672)drawspritetoscreen(shade,canvas,1536-x,seam-360);
        }
        if(seam<486){
            changedrawmethod(NULL(),"flipy",1);
            drawspritetoscreen(shade,canvas,-x,seam+360);
            if(x>672)drawspritetoscreen(shade,canvas,1536-x,seam+360);
        }
    }
    changedrawmethod(NULL(),"reset",1);
    // White is neutral in multiply mode. Exclude every gap in the panel and rim.
    int panel;
    for(panel=0;panel<6;panel++){
        int left=panel*2280-cx;
        if(left>=864 || left<=-2280)continue;
        void cut=getlocalvar("gemShadeCut"+panel);
        if(cut==NULL()){
            cut=loadsprite("data/bgs/temple3-0-road/shade-cut"+panel+".png");
            if(cut==NULL())return;
            setlocalvar("gemShadeCut"+panel,cut);
        }
        drawspritetoscreen(cut,canvas,left,-cy);
    }
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"alpha",2);
    drawscreen(canvas,0,0,openborvariant("PLAYER_MAX_Z")+1200);
    changedrawmethod(NULL(),"reset",1);
}

// The constellation stays in screen space as the camera climbs.
void main()
{
    geminiBirds();
    drawGemEntrances();
    // The paused frame already contains both blends. Do not accumulate them.
    if(!openborvariant("game_paused") && !getglobalvar("special_covers_scenery")){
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
    void canvas=getlocalvar("gemShadeCanvas");
    if(canvas!=NULL())free(canvas);
    int panel;
    for(panel=0;panel<6;panel++){
        void cut=getlocalvar("gemShadeCut"+panel);
        if(cut!=NULL())free(cut);
    }
    void flare=getlocalvar("gemFlare");
    if(flare!=NULL())free(flare);
    int j;
    for(j=0;j<8;j++){
        void art=getlocalvar("leapSprite"+j);
        if(art!=NULL())free(art);
    }
    for(j=0;j<37;j++){
        void sprite=getlocalvar("campArt"+j);
        if(sprite!=NULL())free(sprite);
    }
    freeRoadFaunaKind("bird");
    void icon=getlocalvar("gemIcon");
    if(icon!=NULL())free(icon);
}


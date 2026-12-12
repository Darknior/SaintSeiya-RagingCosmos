#import "data/bgs/temple13D-boss/throne-room/pope-entrance.c"

void drawPopeWhiteCurtain(int now)
{
    int frame=(now/380)%8;
    void key="pope_white_curtain_"+frame;
    void sprite=getlocalvar(key);
    if(sprite==NULL()){
        sprite=loadsprite("data/bgs/temple13D-boss/throne-room/white-curtain-"+frame+".png");
        if(sprite==NULL())return;
        setlocalvar(key,sprite);
    }

    int x=trunc(480+openborvariant("gfx_x_offset")-openborvariant("xpos"));
    int y=trunc(30+openborvariant("gfx_y_offset")-openborvariant("ypos"));
    int layer=openborvariant("PLAYER_MIN_Z")-44;
    changedrawmethod(NULL(),"reset",1);
    drawsprite(sprite,x,y,layer);
}

void drawPopeBrazier(void pedestal, int x, int y, int layer, int frame, int scale)
{
    setdrawmethod(NULL(),1,scale,scale,0,0,0,0);
    drawsprite(pedestal,x-20*scale/256,y-54*scale/256,layer);
    changedrawmethod(NULL(),"reset",1);

    void key="pope_brazier_flame_"+frame;
    void flame=getlocalvar(key);
    if(flame==NULL()){
        flame=loadsprite("data/bgs/temple13D-boss/throne-room/brazier-flame-"+frame+".png");
        if(flame==NULL())return;
        setlocalvar(key,flame);
    }
    setdrawmethod(NULL(),1,scale,scale,0,0,0,1);
    drawsprite(flame,x-12*scale/256,y-90*scale/256,layer+1);
    changedrawmethod(NULL(),"reset",1);
}

void drawPopeBraziers(int now)
{
    void pedestal=getlocalvar("pope_stone_brazier");
    if(pedestal==NULL()){
        pedestal=loadsprite("data/bgs/temple13D-boss/throne-room/stone-brazier.png");
        if(pedestal==NULL())return;
        setlocalvar("pope_stone_brazier",pedestal);
    }
    int cameraX=trunc(openborvariant("gfx_x_offset")-openborvariant("xpos"));
    int cameraY=trunc(openborvariant("gfx_y_offset")-openborvariant("ypos"));
    int throneLayer=openborvariant("PLAYER_MIN_Z")-42;
    int tick=now/125;
    drawPopeBrazier(pedestal,cameraX+536,cameraY+302,throneLayer,tick%8,256);
    drawPopeBrazier(pedestal,cameraX+664,cameraY+302,throneLayer,(tick+3)%8,256);
    drawPopeBrazier(pedestal,cameraX+436,cameraY+351,351,(tick+6)%8,336);
    drawPopeBrazier(pedestal,cameraX+764,cameraY+351,351,(tick+2)%8,336);
    drawPopeBrazier(pedestal,cameraX+157,cameraY+505,505,(tick+4)%8,416);
    drawPopeBrazier(pedestal,cameraX+1043,cameraY+505,505,(tick+7)%8,416);
}

void drawPopeEntranceFade(int now)
{
    void start=getlocalvar("pope_palace_start");
    if(start==NULL()){
        start=now;
        setlocalvar("pope_palace_start",start);
    }
    int elapsed=now-start;
    int duration=700;
    if(elapsed>=duration)return;
    int shade=elapsed*255/duration;
    int mode=2;
    if(shade==0)mode=0;
    drawbox(0,0,openborvariant("hresolution"),openborvariant("vresolution"),
            1000000100,rgbcolor(shade,shade,shade),mode);
}

void main()
{
    if(openborvariant("game_paused"))return;
    int now=openborvariant("ticks");
    drawPopeWhiteCurtain(now);
    drawPopeBraziers(now);
    drawPopeEntranceActor();
    drawPopeEntranceFade(now);
}

void ondestroy()
{
    freePopeEntranceActor();
    int frame;
    for(frame=0;frame<8;frame++){
        void sprite=getlocalvar("pope_white_curtain_"+frame);
        if(sprite!=NULL())free(sprite);
        void flame=getlocalvar("pope_brazier_flame_"+frame);
        if(flame!=NULL())free(flame);
    }
    void pedestal=getlocalvar("pope_stone_brazier");
    if(pedestal!=NULL())free(pedestal);
}


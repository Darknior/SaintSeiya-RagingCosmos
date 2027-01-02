#import "data/scripts/library/temple_exit_draw.c"
// Match the 2C approach scale and timing. The standing pose is the live enemy.
void drawCancerLeap(void guard,int age)
{
    int staff=getentityproperty(guard,"defaultname")=="staff3c";
    int depth=trunc(getentityvar(guard,"entryZ"));
    int tx=trunc(getentityvar(guard,"entryX")-openborvariant("xpos"));
    int tz=depth-trunc(openborvariant("ypos"));
    int left=tx<432;
    int px=left ? 144 : 720;
    int py=610;
    int layer=openborvariant("PLAYER_MAX_Z")+900+staff;
    int zoom=768;
    int landing=staff ? 256 : 192;
    int feet=staff ? 111 : 107;
    int width=staff ? 104 : 64;
    int pose=0;
    void label="ready";
    int floorY=tz;
    if(age<240)py+=trunc(215*(240-age)/240.0);
    if(age>=450 && age<1170){
        pose=1;
        label="jump";
        feet=staff ? 92 : 88;
        width=staff ? 108 : 72;
        float p=(age-450)/720.0;
        zoom=trunc(landing+(768-landing)*(1-p)*(1-p));
        px+=trunc((tx-px)*p);
        py=trunc(610+(tz-610)*p-528*p*(1-p));
        floorY=trunc(378+(tz-378)*p);
    }else if(age>=1170){
        pose=2;
        label="land";
        feet=staff ? 86 : 82;
        width=staff ? 101 : 87;
        zoom=landing;
        px=tx;
        py=tz;
        layer=depth;
    }
    void key="leapSprite"+(staff*3+pose);
    void art=getlocalvar(key);
    if(art==NULL()){
        void model=staff ? "staff3c" : "guard3c";
        art=loadsprite("data/chars/guards3c/"+model+"/entry-"+model+"/"+label+".png");
        if(art==NULL())return;
        setlocalvar(key,art);
    }
    int half=trunc(width*zoom/512);
    int sx=(left ? px-half : px+half)+openborvariant("gfx_x_offset");
    int dy=openborvariant("gfx_y_offset");
    if(age>=450 && py<=378){
        if(floorY<py)floorY=py;
        int flat=trunc(zoom*44/256);
        changedrawmethod(NULL(),"reset",1);
        changedrawmethod(NULL(),"enabled",1);
        changedrawmethod(NULL(),"fillcolor",rgbcolor(18,9,24));
        changedrawmethod(NULL(),"alpha",6);
        changedrawmethod(NULL(),"scalex",zoom);
        changedrawmethod(NULL(),"scaley",flat);
        changedrawmethod(NULL(),"flipx",!left);
        changedrawmethod(NULL(),"flipy",1);
        drawsprite(art,sx,floorY+dy+trunc(feet*flat/256),depth-1);
    }
    changedrawmethod(NULL(),"reset",1);
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"scalex",zoom);
    changedrawmethod(NULL(),"scaley",zoom);
    changedrawmethod(NULL(),"flipx",!left);
    drawsprite(art,sx,py+dy-trunc(feet*zoom/256),layer);
    changedrawmethod(NULL(),"reset",1);
}

// The front cornice runs at world Z 378. Grip offsets are measured on
// each frame so the hands stay on the lip during the pull-up.
void drawCancerClimb(void guard,int age)
{
    int depth=trunc(getentityvar(guard,"entryZ"));
    int x=trunc(getentityvar(guard,"entryX")-openborvariant("xpos"));
    int flip=x>=432;
    int layer=openborvariant("PLAYER_MAX_Z")+2;
    int frame=0;
    int pivot=16;
    int top=489-trunc(36*age/180.0);
    if(age>=180 && age<320){
        frame=1;
        pivot=24;
        top=466-trunc(24*(age-180)/140.0);
    }else if(age>=320 && age<510){
        frame=2;
        pivot=25;
        top=421-trunc(23*(age-320)/190.0);
    }else if(age>=510 && age<650){
        frame=1;
        pivot=24;
        top=414-trunc(15*(age-510)/140.0);
    }else if(age>=650 && age<925){
        frame=3;
        pivot=18;
        top=377;
    }else if(age>=925 && age<1085){
        frame=4;
        pivot=27;
        top=378-20;
    }else if(age>=1085 && age<1245){
        frame=5;
        pivot=26;
        top=378-49;
    }else if(age>=1245 && age<1430){
        frame=6;
        pivot=26;
        top=378-48-trunc(6*(age-1245)/185.0);
    }else if(age>=1430){
        frame=7;
        pivot=35;
        int progress=age-1430;
        if(progress>140)progress=140;
        int floorY=378-trunc((378-depth)*progress/140.0);
        top=floorY-71;
        layer=floorY;
    }
    void key="climbSprite"+frame;
    void art=getlocalvar(key);
    if(art==NULL()){
        art=loadsprite("data/bgs/temple4A-road/climb/climb-"+frame+".png");
        if(art==NULL())return;
        setlocalvar(key,art);
    }
    int sx=x+openborvariant("gfx_x_offset")+(flip ? pivot : -pivot);
    int dy=openborvariant("gfx_y_offset")-trunc(openborvariant("ypos"));
    if(frame==7){
        changedrawmethod(NULL(),"reset",1);
        changedrawmethod(NULL(),"enabled",1);
        changedrawmethod(NULL(),"fillcolor",rgbcolor(18,9,24));
        changedrawmethod(NULL(),"alpha",6);
        changedrawmethod(NULL(),"scaley",44);
        changedrawmethod(NULL(),"flipx",flip);
        changedrawmethod(NULL(),"flipy",1);
        drawsprite(art,sx,top+dy+83,layer-1);
    }
    changedrawmethod(NULL(),"reset",1);
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"flipx",flip);
    drawsprite(art,sx,top+dy,layer);
    changedrawmethod(NULL(),"reset",1);
}

void main()
{
    int ms=trunc(openborvariant("elapsed_time")*1000.0/openborvariant("game_speed"));
    retireTempleExitArt(ms);
    int i;
    for(i=0;i<openborvariant("ent_max");i++){
        void guard=getentity(i);
        if(guard==NULL() || getentityproperty(guard,"type")!=openborconstant("TYPE_ENEMY"))continue;
        if(getentityvar(guard,"doorSide")){drawTempleExit(guard,ms,4);continue;}
        void start=getentityvar(guard,"leapStart");
        if(start==NULL() || getentityvar(guard,"landed") || getentityproperty(guard,"dead"))continue;
        if(getentityvar(guard,"bridgeClimb"))drawCancerClimb(guard,ms-start);
        else drawCancerLeap(guard,ms-start);
    }
}

void ondestroy()
{
    freeTempleExitArt();
    int i;
    for(i=0;i<8;i++){
        void frame=getlocalvar("climbSprite"+i);
        if(frame!=NULL())free(frame);
    }
    for(i=0;i<6;i++){
        void art=getlocalvar("leapSprite"+i);
        if(art!=NULL())free(art);
    }
}

#import "data/scripts/library/temple_exit_draw.c"
#import "data/bgs/temple2C-road/fauna/render.c"
#import "data/bgs/temple2C-road/grass.c"
#import "data/bgs/temple2C-road/bounds.c"
#import "data/scripts/library/ground_pebbles.c"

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
    // The purple staff guard must cover the yellow guard during the foreground leap.
    int layer=openborvariant("PLAYER_MAX_Z")+900+(kind ? 1 : 0);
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
        if(age<1170 && tz<408)floorY+=trunc((408-tz)*(1170-age)/720.0);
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

// Use world coordinates so each shadow follows the stairs and impact shake.
void drawAscentClouds(int cx, int cy, int now)
{
    if(getglobalvar("special_covers_scenery"))return;
    void shade=getlocalvar("ascentShade");
    if(shade==NULL()){
        shade=loadsprite("data/bgs/temple1/ground-pebbles/aries-cloud-banks.png");
        if(shade==NULL())return;
        setlocalvar("ascentShade",shade);
    }
    void canvas=getlocalvar("ascentShadowMap");
    if(canvas==NULL()){
        canvas=allocscreen(864,486);
        if(canvas==NULL())return;
        setlocalvar("ascentShadowMap",canvas);
    }
    int white=rgbcolor(255,255,255);
    changedrawmethod(NULL(),"reset",1);
    drawboxtoscreen(canvas,0,0,864,486,white,0);
    int drift=trunc(now*4.0/30.0*1.2375*1536.0/900);
    int bank;
    changedrawmethod(NULL(),"enabled",1);
    // Pair each 360px band with its reflection at the dense edge.
    for(bank=0;bank<12;bank++){
        int seam=7820-bank*720-cy;
        if(seam<=-360 || seam>=846)continue;
        int x=(cx+drift+1280+bank*587)%2560;
        if(seam>0){
            changedrawmethod(NULL(),"flipy",0);
            drawspritetoscreen(shade,canvas,-x,seam-360);
            if(x>1696)drawspritetoscreen(shade,canvas,2560-x,seam-360);
        }
        if(seam<486){
            changedrawmethod(NULL(),"flipy",1);
            drawspritetoscreen(shade,canvas,-x,seam+360);
            if(x>1696)drawspritetoscreen(shade,canvas,2560-x,seam+360);
        }
    }
    changedrawmethod(NULL(),"reset",1);
    // Only the summit exposes the distant valley through the panel.
    if(cy<227){
        void cut=getlocalvar("ascentSkyCut");
        if(cut==NULL()){
            cut=loadsprite("data/bgs/temple2C-road/summit-shade-cut.png");
            if(cut==NULL())return;
            setlocalvar("ascentSkyCut",cut);
        }
        drawspritetoscreen(cut,canvas,-cx,-cy);
        if(cy<0)drawboxtoscreen(canvas,0,0,864,-cy,white,0);
    }
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"alpha",2);
    drawscreen(canvas,0,0,openborvariant("PLAYER_MAX_Z")+1200);
    changedrawmethod(NULL(),"reset",1);
}

void main()
{
    int ms=trunc(openborvariant("elapsed_time")*1000.0/openborvariant("game_speed"));
    retireTempleExitArt(ms);
    int j;
    for(j=0;j<openborvariant("ent_max");j++){
        void guard=getentity(j);
        if(guard==NULL() || getentityproperty(guard,"type")!=openborconstant("TYPE_ENEMY"))continue;
        if(getentityvar(guard,"doorSide")){drawTempleExit(guard,ms,2);continue;}
        void start=getentityvar(guard,"leapStart");
        if(start==NULL() || ms<start || ms-start>=1550)continue;
        int depth=trunc(getentityproperty(guard,"z"));
        int tx=trunc(getentityproperty(guard,"x")-openborvariant("xpos"))+openborvariant("gfx_x_offset");
        int tz=depth-trunc(openborvariant("ypos"))+openborvariant("gfx_y_offset");
        drawLeap(ms-start,tx,tz,depth,getentityvar(guard,"leapArt")-1,guard);
    }
    if(openborvariant("game_paused"))return;
    int now=openborvariant("elapsed_time");
    int shake=openborvariant("gfx_y_offset");
    void last=getlocalvar("stone_offset");
    void start=getlocalvar("stone_impact");
    float age=1.0;
    if(start!=NULL())age=(now-start)*1.0/openborvariant("game_speed");
    if(last!=NULL() && age>=0.42 && (shake-last>=2 || last-shake>=2)){
        setlocalvar("stone_impact",now);
        age=0.0;
    }
    setlocalvar("stone_offset",shake);

    int cx=trunc(openborvariant("xpos"))-openborvariant("gfx_x_offset");
    int cy=trunc(openborvariant("ypos"))-shake;
    int layer=openborvariant("hole_z")+1;
    int shadow=rgbcolor(79,45,59);
    changedrawmethod(NULL(),"reset",1);
    drawAscentGrass(cx,cy,now,layer);
    drawPlateauFauna(now,cx,cy);
    drawAscentClouds(cx,cy,now);
    // Stable world-space slots. Only sample the visible part of the climb.
    int i;
    for(i=trunc(cy/14);i<=trunc((cy+510)/14);i++){
        int depth=i*14+(i*37+i*i*7)%13;
        if(depth<495 || depth>5688)continue;
        int left=trunc(ascentBound(0,depth))+12;
        int right=trunc(ascentBound(2000,depth))-12;
        int x=left+(i*173+i*i*31+29)%(right-left)-cx;
        if(x< -12 || x>876)continue;
        int y=depth-cy;
        int shape=(i*5+trunc(i/7))%8;
        void stone=getlocalvar("ground_pebble_"+shape);
        if(stone==NULL()){
            stone=loadsprite("data/bgs/temple0/ground-pebbles/pebble-"+shape+".png");
            if(stone==NULL())continue;
            setlocalvar("ground_pebble_"+shape,stone);
        }
        float t=(age-(i%6)*0.013)/(0.22+0.025*(i%5));
        int lift=0;
        if(t>0 && t<1)lift=trunc(4.0*t*(1.0-t)*(3+i%4)+0.5);
        // Vary scale independently of the shape, anchored at ground contact.
        int size=(i*3+trunc(i/11))%5;
        int scale=288+size*40;
        int half=trunc((2+trunc(shape/4))*scale/256.0+0.5);
        drawbox(x-half,y+1,2*half+1,1,layer,shadow,6);
        changedrawmethod(NULL(),"enabled",1);
        changedrawmethod(NULL(),"scalex",scale);
        changedrawmethod(NULL(),"scaley",scale);
        drawsprite(stone,x-trunc(5*scale/256.0),y-trunc(7*scale/256.0)-lift,layer+1);
        changedrawmethod(NULL(),"reset",1);
    }
}

void ondestroy()
{
    freeTempleExitArt();
    int j;
    for(j=0;j<8;j++){
        void art=getlocalvar("leapSprite"+j);
        if(art!=NULL())free(art);
    }
    void shade=getlocalvar("ascentShade");
    void mapBuffer=getlocalvar("ascentShadowMap");
    void cut=getlocalvar("ascentSkyCut");
    if(shade!=NULL())free(shade);
    if(mapBuffer!=NULL())free(mapBuffer);
    if(cut!=NULL())free(cut);
    freePlateauFauna();
    freeAscentGrass();
    freeGroundPebbles();
}


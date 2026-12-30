#import "data/scripts/library/floor_reflections.c"

#define POOL_DEPTH 39

void poolRing(int x,int y,int z,int phase)
{
    int radius=15+phase/18;
    int light=trunc((1000-phase)*0.16);
    int color=rgbcolor(light/2,light,light);
    int i;
    for(i=0;i<52;i++){
        int a=trunc(i*360.0/52);
        int px=x+trunc(radius*cos(a));
        int py=y+trunc(radius*0.18*sin(a));
        int width=1+trunc(radius*0.12*sin(a)*sin(a));
        drawbox(px-width/2,py,width,1,z,color,1);
    }
}

// OpenBOR 7735 uses the supplied clip directly, even beyond the back buffer.
// Intersect it with the viewport after applying camera and impact offsets.
int poolClip(int x,int y,int w,int h)
{
    int right=x+w;
    int bottom=y+h;
    int width=openborvariant("hresolution");
    int height=openborvariant("vresolution");
    if(x<0)x=0;
    if(y<0)y=0;
    if(right>width)right=width;
    if(bottom>height)bottom=height;
    if(right<=x || bottom<=y)return 0;
    changedrawmethod(NULL(),"clip",x,y,right-x,bottom-y);
    return 1;
}

// Sample the falling water in narrow vertical ribbons. Leave the lip fixed.
void cascade(int wx,int top,int width,int cx,int cy,int ms)
{
    int x=wx-cx;
    if(x< -70 || x>934)return;
    int z=openborvariant("hole_z")+5;
    int bottom=322-cy;
    int i;
    void panelArt=getlocalvar("pool");
    ms+=wx*7;
    changedrawmethod(NULL(),"enabled",1);
    for(i=0;i<width;i+=4){
        int shift=(ms/6+i*7)%27-13;
        if(wx==977){
            if(panelArt!=NULL() && poolClip(x-width/2+i,top-cy,4,26))drawsprite(panelArt,-cx,shift-cy,z);
            if(panelArt!=NULL() && poolClip(x-width/2+i,263-cy,4,45))drawsprite(panelArt,-cx,shift-cy,z);
            continue;
        }
        if(panelArt!=NULL() && poolClip(x-width/2+i,top-cy,4,308-top))
            drawsprite(panelArt,-cx,shift-cy,z);
    }
    changedrawmethod(NULL(),"reset",1);
    for(i=0;i<32;i++){
        int p=(ms+i*173)%540;
        int dx=(i*17)%width-width/2;
        int dy=trunc((309-top)*p*(p+480)/550800.0);
        drawbox(x+dx,top+dy-cy,1,3+i%10,z+1,rgbcolor(57,112,137),1);
    }
    // Ballistic droplets, foam and expanding ripples.
    for(i=0;i<32;i++){
        int t=(ms+i*137)%470;
        int side=1-2*(i%2);
        int px=x+side*(i%13+trunc((17+i%28)*t/470.0));
        int py=bottom-trunc((11+i*13%30)*t*(470-t)/55225.0);
        drawbox(px,py,1+i%2,1+i%3,z+2,rgbcolor(120,196,224),1);
        drawbox(x+(i*19)%54-27,bottom-3+trunc(4*sin(i*57+ms*0.9)),3,2,z+1,rgbcolor(77,139,164),1);
    }
    for(i=0;i<2;i++){
        int phase=(ms+i*460)%920;
        poolRing(x,bottom+1,z+1,phase);
    }
}

void aquariusFire(int wx,int foot,int size,int cx,int cy,int ms)
{
    int x=wx-cx;
    int y=foot-cy;
    if(x< -90 || x>954)return;
    int z=openborvariant("hole_z")+5;
    int i;
    void panelArt=getlocalvar("pool");
    ms+=wx*13;
// Rebuild the niche behind the baked fire from unlit masonry above it.
    void panelArt=getlocalvar("pool");
    int big=size>60;
    int h=big ? 102 : 60;
    changedrawmethod(NULL(),"enabled",1);
    // Continue the horizontal stone courses from both sides of the fire.
    int strip=12;
    if(wx<8000 && !big && panelArt!=NULL()){
        if(poolClip(x-21,y-60,42,30))drawsprite(panelArt,x-1754,y-156,z);
        if(poolClip(x-21,y-30,42,30))drawsprite(panelArt,x-1754,y-126,z);
    }
    if(big)
    for(i=0;i<3;i++){
        int dx=i*strip;
        if(panelArt!=NULL() && poolClip(x+dx,y-h,strip,h))
            drawsprite(panelArt,-cx+dx-3*strip,-cy,z);
        if(panelArt!=NULL() && poolClip(x-dx-strip,y-h,strip,h))
            drawsprite(panelArt,-cx-dx+3*strip,-cy,z);
    }
    changedrawmethod(NULL(),"reset",1);
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"alpha",1);
    // Match the Lion hall's 16 Hz halo and 6.25 Hz fire.
    int frame=trunc(ms*0.016)%12;
    void key="poolHalo"+frame;
    void glow=getlocalvar(key);
    if(glow==NULL()){
        glow=loadsprite("data/bgs/temple5D-boss/torch-halos/halo-"+frame+".png");
        if(glow!=NULL())setlocalvar(key,glow);
    }
    if(glow!=NULL())drawsprite(glow,x-90,y-79-size/3,z+1);
    int f=trunc(ms*0.00625)%8;
    void fireKey="poolFire"+f;
    if(big)fireKey="poolLarge"+f;
    void fire=getlocalvar(fireKey);
    if(fire==NULL()){
        if(big)fire=loadsprite("data/bgs/temple5D-boss/flame/e_2-"+f+".png");
        else fire=loadsprite("data/bgs/temple5D-boss/torch-halos/fire-"+f+".png");
        if(fire!=NULL())setlocalvar(fireKey,fire);
    }
    if(fire!=NULL()){
        int width=big ? 48 : 27;
        changedrawmethod(NULL(),"scalex",big ? 350 : 329);
        changedrawmethod(NULL(),"scaley",big ? 256 : trunc(size*256/52));
        int anchor=size-1;
        if(big){
            anchor=86;
            if(f==1 || f==5)anchor=84;
            if(f==2)anchor=85;
            if(f==3 || f==7)anchor=78;
        }
        drawsprite(fire,x-width/2,y-anchor,z+2);
    }
    changedrawmethod(NULL(),"reset",1);
}
void aquariusLayer(void key,int x,int y,int layer)
{
    void art=getlocalvar(key);
    if(art==NULL()){
        art=loadsprite("data/bgs/temple11C-road/"+key+".png");
        if(art==NULL())return;
        setlocalvar(key,art);
    }
    drawsprite(art,x,y,layer);
}

void aquariusVista(int cx,int cy,int ms)
{
    int base=openborvariant("hole_z");
    int shake=openborvariant("gfx_x_offset");
    int dy=openborvariant("gfx_y_offset");
    changedrawmethod(NULL(),"enabled",1);
    if(!poolClip(0,-cy,864,322)){
        changedrawmethod(NULL(),"reset",1);
        return;
    }
    aquariusLayer("sky",0,dy,base+1);
    float cloudTime=ms*0.42;
    int i;
    for(i=0;i<8;i++){
        int id=i%4;
        int speed=9+id*3;
        int x=(i*347+1580+trunc(cloudTime*0.001*speed)-trunc(cx*0.025))%1320-375;
        int y=26+(i*53)%121;
        if(x<864 && x> -360)aquariusLayer("cloud"+id,x,y+dy,base+2);
    }
    aquariusLayer("mountains",-trunc(openborvariant("xpos")*0.06)+shake,-45+dy,base+3);
    // Low clouds drift in front of the peaks, behind the pool rim.
    changedrawmethod(NULL(),"alpha",1);
    for(i=0;i<4;i++){
        int cloudX=(1630+i*337+trunc(cloudTime*(0.022+i*0.003))-trunc(cx*0.17))%1320-375;
        int cloudY=187+(i*37)%57+dy;
        if(cloudX<864 && cloudX> -360)aquariusLayer("cloud"+i,cloudX,cloudY,base+4);
    }
    changedrawmethod(NULL(),"alpha",0);
    for(i=0;i<7;i++){
        int group=i>=4;
        int bx=(1590+group*480+i*38+trunc(ms*(0.048+group*0.014))-trunc(cx*0.12))%1240-160;
        int by=55+i*10+trunc(10*sin(ms*0.055+i*39))+dy;
        if(bx<864 && bx> -22){
            int wing=(trunc(ms*0.011)+i*2)%6;
            void birdKey="poolBird"+wing;
            void birdArt=getlocalvar(birdKey);
            if(birdArt==NULL()){
                birdArt=loadsprite("data/bgs/temple2A-road/fauna/bird-"+wing+".png");
                if(birdArt!=NULL())setlocalvar(birdKey,birdArt);
            }
            if(birdArt!=NULL())drawsprite(birdArt,bx,by,base+4);
        }
    }
    // The stone rim follows the pool, behind the colonnade.
    for(i=0;i<11;i++){
        int rimX=i*850-140-cx;
        if(rimX<864 && rimX> -900)aquariusLayer("bank",rimX,235-cy,base+4);
    }
    if(poolClip(-cx,-cy,7830,322))aquariusLayer("ruins",-cx,-cy,base+4);
    // Offset only the isolated leaves, with separate gusts along the gallery.
    int block=trunc(cx/216);
    for(i=block;i<=block+4;i++){
        int sway=trunc(1.48*sin(ms*0.19+i*46)+0.38*sin(ms*0.31+i*25));
        if(sway && poolClip(i*216-cx,-cy,216,322))
            aquariusLayer("ivy",sway-cx,-cy,base+4);
    }
    if(cx>7156 && poolClip(8020-cx,12-cy,620,310))
        aquariusLayer("rotunda",8020-cx,12-cy,base+4);
    changedrawmethod(NULL(),"reset",1);
}

void aquariusPond(int cx,int cy,int ms)
{
    int layer=openborvariant("hole_z")+6;
    int i;
    changedrawmethod(NULL(),"reset",1);
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"alpha",6);
    for(i=0;i<4;i++){
        int travel=trunc(ms*(i<3 ? 0.036 : 0.051));
        int fx=(13000+190+i*63+travel-cx)%1280-72;
        if(i==3)fx=(21000+cx+travel)%1160;
        if(i==3)fx=965-fx;
        if(fx< -40 || fx>905)continue;
        int fy=365+i*23+trunc(8*sin(ms*0.093+i*51)+4*sin(ms*0.18+i*19))-cy;
        int frame=(ms/102+i*2)%6;
        if(i==1 || i==3)frame+=6;
        changedrawmethod(NULL(),"flipx",i==3);
        aquariusLayer("swim"+frame,fx,fy,layer);
    }
    changedrawmethod(NULL(),"reset",1);
    for(i=0;i<17;i++){
        int px=88+i*510+(i*79)%113-cx+trunc(5*sin(ms*0.062+i*71));
        if(px< -66 || px>864)continue;
        int py=329+(i*17)%27-cy+trunc(1.7*sin(ms*0.19+i*67));
        aquariusLayer("pad"+(i%3),px,py,layer+1);
    }
}

void aquariusShore(int cy,int ms)
{
    int scroll=trunc(openborvariant("xpos")*1.12)-openborvariant("gfx_x_offset");
    int depth=openborvariant("hole_z")+170;
    if(getglobalvar("special_covers_scenery"))depth=openborvariant("hole_z")+7;
    int i;
    changedrawmethod(NULL(),"reset",1);
    for(i=0;i<20;i++){
        int x=i*468-104+(i*137)%223-scroll;
        int kind=(i*5+2*(i/6))%6;
        if(i==18){x=8640-scroll;kind=1;}
        if(i==19){x=9345-scroll;kind=3;}
        if(x< -240 || x>=864)continue;
        int y=419+(i*7)%12-cy;
        if(kind==4)y=415-cy;
        if(i==0 || i==19)y=415-cy;
        int phase=(trunc(ms/180.0)+i*3)%8;
        aquariusLayer("shore"+(kind+6*phase),x,y,depth);
    }
}

void releaseVista()
{
    int i;
    for(i=0;i<203;i++){
        void key="cloud"+i;
        if(i==4)key="sky";
        if(i==5)key="mountains";
        if(i==6)key="ruins";
        if(i>=7)key="poolHalo"+(i-7);
        if(i>=19)key="poolFire"+(i-19);
        if(i>=27)key="poolLarge"+(i-27);
        if(i==35)key="rotunda";
        if(i==36)key="bank";
        if(i==37)key="ivy";
        if(i>=38)key="poolBird"+(i-38);
        if(i>=44)key="swim"+(i-44);
        if(i>=56)key="pad"+(i-56);
        if(i>=59)key="shaft"+(i-59);
        if(i>=155)key="shore"+(i-155);
        void art=getlocalvar(key);
        if(art!=NULL())free(art);
        setlocalvar(key,NULL());
    }
}


void main()
{
    if(openborvariant("game_paused"))return;
    int now=openborvariant("elapsed_time");
    int ms=trunc(now*1000.0/openborvariant("game_speed"));
    int cx=trunc(openborvariant("xpos"))-openborvariant("gfx_x_offset");
    int cy=trunc(openborvariant("ypos"))-openborvariant("gfx_y_offset");
    void pool=getlocalvar("pool");
    if(pool==NULL()){
        pool=loadsprite("data/bgs/temple11C-road/aquarius.png");
        setlocalvar("pool",pool);
    }
    // Impact effects can leave the shared draw method scaled. Clips are in
    // screen pixels, so always sample the panel at its native size.
    changedrawmethod(NULL(),"reset",1);
    aquariusVista(cx,cy,ms);
    int row;
    if(pool!=NULL()){
        changedrawmethod(NULL(),"enabled",1);
        // Displace narrow bands under the waterline, keeping the masonry fixed.
        for(row=324;row<502;row+=4){
            int offset=trunc(2.6*sin(row*19+ms*0.16)+1.4*sin(row*7-ms*0.09));
            if(!offset)continue;
            if(!poolClip(0,row-cy,864,4))continue;
            drawsprite(pool,-cx+offset,-cy,openborvariant("hole_z")+1);
        }
        changedrawmethod(NULL(),"reset",1);
    }
    // Keep beams anchored to each opening, with independent animation phases.
    int arch;
    for(arch=0;arch<4;arch++){
        int beamX=0;
        if(arch==1)beamX=1122;
        if(arch==2)beamX=4320;
        if(arch==3)beamX=6760;
        beamX-=cx;
        if(beamX<= -324 || beamX>=864)continue;
        int localTime=ms+arch*920;
        changedrawmethod(NULL(),"enabled",1);
        changedrawmethod(NULL(),"alpha",1);
        aquariusLayer("shaft"+((localTime/40)%96),beamX,-cy+trunc(5*sin(localTime*0.09375)),openborvariant("hole_z")+5);
        changedrawmethod(NULL(),"reset",1);
    }
    cascade(977,198,36,cx,cy,ms);
    cascade(2114,105,36,cx,cy,ms);
    cascade(2614,184,20,cx,cy,ms);
    cascade(3248,184,20,cx,cy,ms);
    cascade(3747,105,36,cx,cy,ms);
    cascade(7199,179,32,cx,cy,ms);
    cascade(7390,232,12,cx,cy,ms);
    aquariusFire(1754,226,90,cx,cy,ms);
    aquariusFire(2931,264,57,cx,cy,ms);
    aquariusFire(4110,226,90,cx,cy,ms);
    aquariusFire(8115,266,51,cx,cy,ms);
    aquariusFire(8545,266,51,cx,cy,ms);
    aquariusPond(cx,cy,ms);
    drawSurfaceReflections(POOL_DEPTH);
    waterSplash(pool,cx,cy,ms);
    aquariusShore(cy,ms);
}

void ondestroy()
{
    releaseVista();
    freeFloorReflections();
    if(getlocalvar("pool")!=NULL())free(getlocalvar("pool"));
}

void wake(void actor,int cx,int cy,int ms)
{
    void stamp=getentityvar(actor,"poolStep");
    if(stamp==NULL() || ms<stamp || ms-stamp>=780)return;
    int x=getentityvar(actor,"poolX")-cx;
    int z=getentityvar(actor,"poolZ");
    int y=z-cy-POOL_DEPTH;
    int age=ms-stamp;
    int heavy=getentityvar(actor,"poolHeavy");
    poolRing(x,y,z+4,trunc(age*1.25));
    int count=heavy ? 48 : 16;
    int i;
    for(i=0;i<count;i++){
        float p=age*1.0/((heavy ? 370 : 210)+i*73%160);
        if(p>=1)continue;
        int side=i%2 ? 1 : -1;
        int dx=side*trunc(6+i*7%16+p*(7+i*19%(heavy ? 58 : 29)));
        int dy=trunc(4*p*(1-p)*(5+i*13%(heavy ? 43 : 17)));
        int size=i%3 ? 1 : 2;
        drawbox(x+dx,y-dy+i%5,size,size+1,z+5,rgbcolor(157,219,251),1);
    }
}

void waterSplash(void pool,int cx,int cy,int ms)
{
    int i;
    int count=openborvariant("ent_max");
    for(i=0;i<count;i++){
        void actor=getentity(i);
        if(actor==NULL() || !getentityproperty(actor,"exists"))continue;
        int type=getentityproperty(actor,"type");
        if(type!=openborconstant("TYPE_PLAYER") && type!=openborconstant("TYPE_ENEMY"))continue;
        int wx=trunc(getentityproperty(actor,"x"));
        int wz=trunc(getentityproperty(actor,"z"));
        int sx=wx-cx;
        int sy=wz-cy;
        if(sx< -100 || sx>964)continue;
        int high=getentityproperty(actor,"a")>POOL_DEPTH;
        int landing=!high && getentityvar(actor,"poolAir")==1;
        setentityvar(actor,"poolAir",high);
        void lastX=getentityvar(actor,"poolLastX");
        int moving=lastX!=NULL() && (lastX!=wx || getentityvar(actor,"poolLastZ")!=wz);
        setentityvar(actor,"poolLastX",wx);
        setentityvar(actor,"poolLastZ",wz);
        if(!high){
            if(pool!=NULL()){
                changedrawmethod(NULL(),"reset",1);
                changedrawmethod(NULL(),"enabled",1);
                changedrawmethod(NULL(),"alpha",6);
                if(poolClip(sx-51,sy-POOL_DEPTH,102,POOL_DEPTH+5))drawsprite(pool,-cx,-cy,wz+2);
                changedrawmethod(NULL(),"reset",1);
            }
            // Add refracted blue light only inside the submerged sprite silhouette.
            void body=getentityproperty(actor,"sprite");
            if(body!=NULL() && getentityproperty(actor,"gfxshadow") && !getentityproperty(actor,"blink")){
                int facing=!getentityproperty(actor,"direction");
                changedrawmethod(NULL(),"enabled",1);
                if(getdrawmethod(actor,"enabled")){
                    facing=facing!=(getdrawmethod(actor,"flipx")!=0);
                    changedrawmethod(NULL(),"scalex",getdrawmethod(actor,"scalex"));
                    changedrawmethod(NULL(),"scaley",getdrawmethod(actor,"scaley"));
                    changedrawmethod(NULL(),"flipy",getdrawmethod(actor,"flipy"));
                    changedrawmethod(NULL(),"shiftx",getdrawmethod(actor,"shiftx"));
                    int angle=getdrawmethod(actor,"rotate");
                    if(!getentityproperty(actor,"direction") && getdrawmethod(actor,"fliprotate"))angle=-angle;
                    changedrawmethod(NULL(),"rotate",angle);
                }
                changedrawmethod(NULL(),"flipx",facing);
                changedrawmethod(NULL(),"fillcolor",rgbcolor(18,76,108));
                changedrawmethod(NULL(),"alpha",1);
                if(poolClip(0,sy-POOL_DEPTH,864,POOL_DEPTH+12))
                    drawsprite(body,sx,sy-trunc(getentityproperty(actor,"a")),wz+2);
                changedrawmethod(NULL(),"reset",1);
            }
            poolRing(sx,sy-POOL_DEPTH,wz+3,(ms+i*73)%1000);
            void last=getentityvar(actor,"poolStep");
            if(landing || (moving && (last==NULL() || ms-last>340))){
                setentityvar(actor,"poolStep",ms);
                setentityvar(actor,"poolX",wx);
                setentityvar(actor,"poolZ",wz);
                setentityvar(actor,"poolHeavy",landing);
                if(landing)spawnStrongSplash(actor);
                else spawnWeakSplash(actor);
            }
        }
        wake(actor,cx,cy,ms);
    }
}


void spawnWeakSplash(void entity)
{
	void vSpawn;
	int dir	= getentityproperty(entity, "direction");
	float x	= getentityproperty(entity, "x");
	float y = POOL_DEPTH;
	float z	= getentityproperty(entity, "z");

	clearspawnentry();
	setspawnentry("name", "splash");
	vSpawn = spawn();
    if(vSpawn==NULL())return;
	changeentityproperty(vSpawn, "direction", dir);
	changeentityproperty(vSpawn, "setlayer", -1);
	changeentityproperty(vSpawn, "position", x, z-1, y);

	clearspawnentry();
	setspawnentry("name", "splash");
	vSpawn = spawn();
    if(vSpawn==NULL())return;
	changeentityproperty(vSpawn, "animation", openborconstant("ANI_FOLLOW1"));
	changeentityproperty(vSpawn, "direction", dir);
	changeentityproperty(vSpawn, "position", x, z+1, y);
}

void spawnStrongSplash(void entity)
{
	void vSpawn;
	int dir	= getentityproperty(entity, "direction");
	float x	= getentityproperty(entity, "x");
	float y = POOL_DEPTH;
	float z	= getentityproperty(entity, "z");

	clearspawnentry();
	setspawnentry("name", "splash");
	vSpawn = spawn();
    if(vSpawn==NULL())return;
	changeentityproperty(vSpawn, "animation", openborconstant("ANI_FOLLOW2"));
	changeentityproperty(vSpawn, "direction", dir);
	changeentityproperty(vSpawn, "setlayer", -1);
	changeentityproperty(vSpawn, "position", x, z-1, y);

	clearspawnentry();
	setspawnentry("name", "splash");
	vSpawn = spawn();
    if(vSpawn==NULL())return;
	changeentityproperty(vSpawn, "animation", openborconstant("ANI_FOLLOW3"));
	changeentityproperty(vSpawn, "direction", dir);
	changeentityproperty(vSpawn, "position", x, z+1, y);

	clearspawnentry();
	setspawnentry("name", "water");
	vSpawn = spawn();
    if(vSpawn==NULL())return;
	changeentityproperty(vSpawn, "direction", dir);
	changeentityproperty(vSpawn, "position", x, z+1, y);
}

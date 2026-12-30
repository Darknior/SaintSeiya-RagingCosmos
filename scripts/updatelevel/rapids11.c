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
void poolAmbience()
{
    int volume=(openborvariant("effectvol")*595+500)/1000;
    void channel=getlocalvar("poolChannel");
    if(channel!=NULL()){
        if(isactivesample(channel)){
            if(volume>0)return;
            stopchannel(channel);
        }
        setlocalvar("poolChannel",NULL());
    }
    if(volume<=0)return;
    void sample=getlocalvar("poolSample");
    if(sample==NULL()){
        sample=loadsample("data/bgs/temple11C-road/ambiance-aquatique.wav");
        setlocalvar("poolSample",sample);
    }
    if(sample<0)return;
    int played=playsample(sample,1,volume,volume,100,1);
    if(played>=0)setlocalvar("poolChannel",played);
}

void riverArt(int slot,void name,int x,int y,int layer)
{
    void art=getlocalvar(slot);
    if(art==NULL()){
        void path="data/bgs/temple11C-road/"+name+".png";
        if(slot>=6 && slot<=9)path="data/bgs/temple11B-midboss/"+name+".png";
        if(slot==0)path="data/bgs/temple11B-midboss/deck.png";
        if(slot>=11 && slot<=16)path="data/chars/misc/splash/splash0"+(slot-8)+".png";
        art=loadsprite(path);
        if(art==NULL())return;
        setlocalvar(slot,art);
    }
    drawsprite(art,x,y,layer);
}

void riverCrew(int ms,int dy,int sway,int bob)
{
    int i;
    for(i=0;i<openborvariant("ent_max");i++){
        void actor=getentity(i);
        if(actor==NULL())continue;
        int type=getentityproperty(actor,"type");
        int item=type==openborconstant("TYPE_ITEM");
        int enemy=type==openborconstant("TYPE_ENEMY");
        if(!item && !enemy && type!=openborconstant("TYPE_PLAYER"))continue;
        float oldX=getentityproperty(actor,"x");
        float oldZ=getentityproperty(actor,"z");
        // OpenBOR parks collected items at Z=100000. Never clamp them back onto the deck.
        if(item && oldZ>=100000)continue;
        float a=getentityproperty(actor,"a");
        // Preserve walking, knockback and jump altitude in the deck frame.
        void previousX=getentityvar(actor,"raftSway");
        void previousZ=getentityvar(actor,"raftBob");
        if(previousX==NULL())previousX=0;
        if(previousZ==NULL())previousZ=0;
        setentityvar(actor,"raftSway",sway);
        setentityvar(actor,"raftBob",bob);
        float localX=oldX-previousX;
        float lane=oldZ-previousZ;
        // Reserve room for the full swell inside the engine's fixed Z bounds.
        if(lane<354)lane=354;
        if(lane>436)lane=436;
        float x=localX+sway;
        float z=lane+bob;
        if(item){
            if(localX<124)x=124+sway;
            if(localX>740)x=740+sway;
            if(x!=oldX || z!=oldZ)changeentityproperty(actor,"position",x,z,a);
            continue;
        }
        if(enemy && getentityvar(actor,"boarding")==NULL()){
            setentityvar(actor,"boarding",ms+640);
            setentityvar(actor,"lane",lane);
            setentityvar(actor,"side",x<432);
            int total=getlocalvar("crew");
            if(total==NULL())total=0;
            setlocalvar("crew",total+1);
            if(total==11)setlocalvar("dock",ms);
        }
        if(enemy && getentityvar(actor,"boarding")>ms){
            float p=1.0-(getentityvar(actor,"boarding")-ms)/640.0;
            float offset=12+p*158;
            changeentityproperty(actor,"position",(getentityvar(actor,"side") ? offset : 864-offset)+sway,getentityvar(actor,"lane")+bob,(1-p)*(52+255*p));
            continue;
        }
        int edge=100-trunc((lane-350)*0.28);
        if(enemy && (localX<edge || localX>864-edge) && (getentityproperty(actor,"aiflag","falling") || getentityproperty(actor,"dead")) ){
            if(getentityvar(actor,"washed")==NULL()){
                setentityvar(actor,"washed",1);
                void snd=getlocalvar("splashSound");
                if(snd==NULL()){
                    snd=loadsample("data/sounds/splash.wav");
                    setlocalvar("splashSound",snd);
                }
                if(snd>=0)playsample(snd,0,90,90,100,0);
                clearspawnentry();
                setspawnentry("name","splash");
                void splash=spawn();
                if(splash!=NULL())changeentityproperty(splash,"position",x,z,0);
                if(getentityproperty(actor,"health")>0)damageentity(actor,actor,9999,1,openborconstant("ATK_NORMAL"));
                changeentityproperty(actor,"position",x<432 ? -320 : 1184,z,0);
            }
            continue;
        }
        if(getentityvar(actor,"washed")!=NULL()){
            changeentityproperty(actor,"position",x<432 ? -320 : 1184,z,0);
            continue;
        }
        if(localX<edge)x=edge+sway;
        if(localX>864-edge)x=864-edge+sway;
        if(x!=oldX || z!=oldZ)changeentityproperty(actor,"position",x,z,a);
        if(a<3 && getentityproperty(actor,"gfxshadow")){
            changedrawmethod(NULL(),"enabled",1);
            changedrawmethod(NULL(),"fillcolor",rgbcolor(18,9,24));
            changedrawmethod(NULL(),"alpha",6);
            changedrawmethod(NULL(),"scaley",46);
            changedrawmethod(NULL(),"flipx",!getentityproperty(actor,"direction"));
            changedrawmethod(NULL(),"shiftx",160);
            drawsprite(getentityproperty(actor,"sprite"),trunc(x),trunc(z)+dy,openborvariant("hole_z")+11);
            changedrawmethod(NULL(),"reset",1);
        }
    }
}

void main()
{
    int ms=trunc(openborvariant("elapsed_time")*1000.0/openborvariant("game_speed"));
    int layer=openborvariant("hole_z");
    int dy=openborvariant("gfx_y_offset");
    int i;
    changedrawmethod(NULL(),"reset",1);
    if(!openborvariant("game_paused")){
        poolAmbience();

    }
    void dock=getlocalvar("dock");
    int travel=trunc(ms*0.095);
    int progress=0;
    if(dock!=NULL()){
        progress=ms-dock;
        if(progress>5400)progress=5400;
        travel=trunc((dock+progress*(1.0-progress/10800.0))*0.095);
    }
    riverArt(1,"sky",0,dy,layer);
    for(i=0;i<4;i++)riverArt(2+i,"cloud"+i,((i*351+trunc(ms*0.013))%1250)-360,32+i*31+dy,layer+1);
    // Slow ridge and faster pine-covered bank. Overlap the banks at the pine line.
    changedrawmethod(NULL(),"enabled",1);
    int band;
    for(band=0;band<2;band++){
        int span=band ? 1138 : 1090;
        int distance=band ? travel+214 : trunc(travel*0.14)+285;
        int left=-(distance%span);
        // Keep the trailing overlap alive until the last rock leaves the screen.
        if(band)left=-38-((distance-38)%span);
        for(i=0;i<2;i++){
            int flip=band ? 0 : (trunc(distance/span)+i)%2;
            int pos=left+(i+flip)*span;
            changedrawmethod(NULL(),"flipx",flip);
            if(band)riverArt(7,"gorge",pos,-33+dy,layer+5-i);
            else riverArt(6,"summits",pos,33+dy,layer+2);
        }
    }
    changedrawmethod(NULL(),"flipx",0);
    // Low clouds cross the snow line, behind both overlapping riverbanks.
    changedrawmethod(NULL(),"flipx",0);
    changedrawmethod(NULL(),"alpha",1);
    for(i=0;i<5;i++){
        int id=(i+1)%4;
        int drift=trunc(travel*0.23+ms*(0.006+i*0.001));
        int cloudX=(1710+i*269-drift%1320)%1320-360;
        int cloudY=108+(i*53)%103+dy;
        if(cloudX<864 && cloudX> -360)riverArt(2+id,"cloud"+id,cloudX,cloudY,layer+3);
    }
    changedrawmethod(NULL(),"alpha",0);
    // Keep the foam coherent while flexing the current in shallow bands.
    for(i=0;i<224;i+=4){
        int shift=trunc(3*sin(ms*0.21+i*4)+2*sin(i*8-ms*0.33));
        int drift=(trunc(ms*0.196)+12+shift)%910;
        if(!poolClip(0,286+i+dy,864,4))continue;
        riverArt(9,"torrent",-drift,286+dy,layer+6);
        if(drift>46)riverArt(9,"torrent",910-drift,286+dy,layer+6);
    }
    changedrawmethod(NULL(),"reset",1);
    float motion=1.0-progress/5400.0;
    int bob=trunc(motion*(2.4*sin(ms*0.29)+1.4*sin(ms*0.52)));
    int sway=trunc(motion*4*sin(ms*0.14));
    if(!openborvariant("game_paused"))riverCrew(ms,dy,sway,bob);
    riverArt(0,"deck",53+sway,322+dy+bob,layer+9);
    for(i=0;i<96;i++){
        int px=(i*179+1850-trunc(ms*0.28)%920)%920-28;
        int py=291+(i*79)%197+dy;
        drawbox(px,py,4+i%23,1,layer+7,rgbcolor(57,105,126),1);
    }
    for(i=0;i<140;i++){
        int side=i%2;
        int phase=(ms+i*127)%540;
        int y=(i*43)%138;
        int edge=102-y/3-phase/10;
        int x=(side ? 864-edge : edge)+sway;
        int h=trunc((8+i%22)*sin(phase/3.0));
        drawbox(x,336+y+dy+bob-h,1+i%3,2,layer+10,rgbcolor(120,196,233),1);
        drawbox(x-5,337+y+dy+bob,6+i%10,2,layer+8,rgbcolor(86,144,177),1);
    }
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"alpha",1);
    for(i=0;i<8;i++){
        int spray=i%4;
        int right=i>=4;
        int foam=trunc(ms/88+i*1.7)%6;
        int fx=92-spray*13;
        changedrawmethod(NULL(),"scalex",105+spray*7);
        changedrawmethod(NULL(),"scaley",76+spray*8);
        riverArt(11+foam,"",sway+(right ? 864-fx : fx)-48,310+spray*33+dy+bob,layer+10);
    }
    changedrawmethod(NULL(),"reset",1);
    if(progress>0){
        int dockX=1324-trunc(progress*0.101);
        changedrawmethod(NULL(),"enabled",1);
        changedrawmethod(NULL(),"flipx",1);
        riverArt(10,"quay",dockX,316+dy,layer+7);
        changedrawmethod(NULL(),"alpha",6);
        riverArt(17,"quayWet",dockX,316+dy,layer+8);
        changedrawmethod(NULL(),"reset",1);
        if(dockX<864)riverArt(10,"quay",dockX,316+dy,layer+7);
    }
}

void ondestroy()
{
    int i;
    for(i=0;i<=17;i++){
        void art=getlocalvar(i);
        if(art!=NULL())free(art);
    }
    void snd=getlocalvar("splashSound");
    if(snd!=NULL() && snd>=0)unloadsample(snd);
    void channel=getlocalvar("poolChannel");
    if(channel!=NULL()){
        if(isactivesample(channel))stopchannel(channel);
    }
    void sample=getlocalvar("poolSample");
    if(sample!=NULL() && sample>=0)unloadsample(sample);
}

// Keep in sync with the fourteen combat spawns in temple11B-midboss.txt.
#define RAFT_CREW_COUNT 14
#define RAFT_DOCK_MS 5400
#define RAFT_DOCK_HOLD_MS 300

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
            // A looping sample does not follow changes to the effect volume.
            if(volume>0 && getlocalvar("poolVolume")==volume)return;
            stopchannel(channel);
        }
        setlocalvar("poolChannel",NULL());
        setlocalvar("poolVolume",NULL());
    }
    if(volume<=0)return;
    void sample=getlocalvar("poolSample");
    if(sample==NULL()){
        sample=loadsample("data/bgs/temple11C-road/ambiance-aquatique.wav");
        setlocalvar("poolSample",sample);
    }
    if(sample<0)return;
    int played=playsample(sample,1,volume,volume,100,1);
    if(played>=0){
        setlocalvar("poolChannel",played);
        setlocalvar("poolVolume",volume);
    }
}

void riverStar(int x,int y,int ms,int layer)
{
    int period=2150+(x*47)%2700;
    int phase=(ms+x*137)%period;
    if(phase>=1500)return;
    float pulse=sin(phase*0.12);
    int light=trunc(210*pulse*pulse);
    if(light<3)return;
    drawbox(x,y,1,1,layer,rgbcolor(light,light,light),1);
    int r;
    int reach=2+x%4;
    for(r=1;r<=reach;r++){
        int v=light*(reach+1-r)*(reach+1-r)/(reach*reach);
        int color=rgbcolor(v/2,v*4/5,v);
        drawbox(x-r,y,1,1,layer,color,1);
        drawbox(x+r,y,1,1,layer,color,1);
        drawbox(x,y-r,1,1,layer,color,1);
        drawbox(x,y+r,1,1,layer,color,1);
    }
}
void riverArt(int slot,void name,int x,int y,int layer)
{
    void art=getlocalvar(slot);
    if(art==NULL()){
        void path="data/bgs/temple11C-road/"+name+".png";
        if((slot>=6 && slot<=9) || slot>=18)path="data/bgs/temple11B-midboss/"+name+".png";
        if(slot==0)path="data/bgs/temple11B-midboss/deck.png";
        if(slot>=11 && slot<=16)path="data/chars/misc/splash/splash0"+(slot-8)+".png";
        if(slot>=24)path="data/bgs/temple2A-road/fauna/bird-"+(slot-24)+".png";
        if(slot==34)path="data/chars/soldier_blue/rc-guard0.png";
        else if(slot==35)path="data/chars/soldier_stick/rc-guard0.png";
        else if(slot>=30)path="data/chars/soldier_stick/"+name+".png";
        art=loadsprite(path);
        if(art==NULL())return;
        setlocalvar(slot,art);
    }
    drawsprite(art,x,y,layer);
}


// Both rider and boat use the same path until takeoff.
int ferryX(int age,int left)
{
    int x=692-trunc((age-450)*0.245);
    return left ? 864-x : x;
}

void riverFerry(int ms,int dy,int layer,int launch,int left)
{
    int age=ms-launch;
    int cx=ferryX(age,left);
    if(cx< -120 || cx>984)return;
    int y=294+dy+trunc(2*sin(ms*0.42));
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"scalex",76);
    changedrawmethod(NULL(),"scaley",76);
    riverArt(0,"deck",cx-112,y,layer+8);
    changedrawmethod(NULL(),"reset",1);
    int j;
    for(j=0;j<28;j++){
        int phase=(ms+j*73)%450;
        int offset=100+phase/10;
        int py=y+10+j%31;
        drawbox(cx+(left ? -offset : offset),py,3+j%9,1,layer+7,rgbcolor(60,125,155),1);
        drawbox(cx+(left ? 99 : -99),py-trunc(7*sin(phase*0.4)),2,2,layer+9,rgbcolor(100,166,200),1);
    }
}

// Each staff soldier owns a separate boat trajectory. Keep drawing previous
// boats until they leave the screen, even if another wave has already spawned.
void riverFerries(int ms,int dy,int layer)
{
    int i;
    void count=getlocalvar("ferryCount");
    if(count==NULL())return;
    for(i=0;i<count;i++){
        void launch=getlocalvar("ferryStart"+i);
        if(launch!=NULL())riverFerry(ms,dy,layer,launch,getlocalvar("ferryLeft"+i));
    }
}

// Save only the properties that this sequence temporarily overrides.
void protectBoarding(void actor)
{
    setentityvar(actor,"raftInvincible",getentityproperty(actor,"invincible"));
    setentityvar(actor,"raftInvUntil",getentityproperty(actor,"invinctime"));
    setentityvar(actor,"raftNoGrab",getentityproperty(actor,"nograb"));
    changeentityproperty(actor,"noaicontrol",1);
}

void holdBoarding(void actor)
{
    int now=openborvariant("elapsed_time");
    int until=now+openborvariant("game_speed");
    int saved=getentityvar(actor,"raftInvUntil");
    if(saved>until)until=saved;
    changeentityproperty(actor,"invincible",1);
    changeentityproperty(actor,"invinctime",until);
    changeentityproperty(actor,"nograb",1);
}

void releaseBoarding(void actor)
{
    int until=getentityvar(actor,"raftInvUntil");
    int inv=getentityvar(actor,"raftInvincible");
    if(until>0 && until<=openborvariant("elapsed_time")){
        until=0;
        inv=0;
    }
    changeentityproperty(actor,"invincible",inv);
    changeentityproperty(actor,"invinctime",until);
    changeentityproperty(actor,"nograb",getentityvar(actor,"raftNoGrab"));
}

// The combat entity waits above the playfield while the foreground sprite jumps.
int riverBoard(void actor,int ms,int dy,int sway,int bob)
{
    void start=getentityvar(actor,"boarding");
    if(start==NULL() || start<0)return 0;
    int age=ms-start;
    int left=getentityvar(actor,"side");
    int kind=getentityvar(actor,"staff")*3;
    int tx=getentityvar(actor,"deckX")+sway;
    int tz=getentityvar(actor,"lane")+bob;
    int paused=openborvariant("game_paused");
    // Never force a dead or removed fighter back into an idle animation.
    if(getentityproperty(actor,"dead") || getentityproperty(actor,"health")<=0){
        if(!paused){
            if(getentityvar(actor,"ready")==NULL()){
                releaseBoarding(actor);
                // A scripted hit may bypass protection. Let the corpse finish
                // its death sequence on the deck instead of stranding it at a=950.
                changeentityproperty(actor,"position",tx,tz,0);
            }
            changeentityproperty(actor,"noaicontrol",0);
            setentityvar(actor,"boarding",-1);
        }
        return 0;
    }
    if(age>=1550){
        if(!paused){
            if(getentityvar(actor,"ready")==NULL()){
                changeentityproperty(actor,"position",tx,tz,0);
                changeentityproperty(actor,"velocity",0,0,0);
                changeentityproperty(actor,"direction",left);
                changeentityproperty(actor,"takeaction",NULL());
                changeentityproperty(actor,"aiflag","jumping",0);
                changeentityproperty(actor,"aiflag","drop",0);
                changeentityproperty(actor,"aiflag","attacking",0);
                changeentityproperty(actor,"animation",openborconstant("ANI_IDLE"));
                changeentityproperty(actor,"aiflag","idling",1);
                releaseBoarding(actor);
                setentityvar(actor,"ready",1);
            }
            if(age>=1750){
                changeentityproperty(actor,"noaicontrol",0);
                setentityvar(actor,"boarding",-1);
            }
        }
        return 0;
    }
    if(!paused){
        holdBoarding(actor);
        changeentityproperty(actor,"velocity",0,0,0);
        changeentityproperty(actor,"position",tx,tz,950);
    }

    if(kind && age<1170){
        int rx=ferryX(age,left);
        int ry=316+trunc(2*sin(ms*0.42));
        int size=165;
        int frame=trunc(ms/230)%2;
        int ox=44;
        int oy=118;
        void label="idle"+(frame+1);
        if(age>=450){
            float flight=(age-450)/720.0;
            int origin=ferryX(450,left);
            rx=origin+trunc((tx-origin)*flight);
            ry=trunc(316+(tz-316)*flight-125*4*flight*(1-flight));
            size+=trunc(91*flight);
            frame=(age<580 || age>1030) ? 2 : 3;
            label="jump"+(frame-1);
            ox=52;
            oy=130;
            if(age>=900)drawbox(tx-19,tz+dy-2,38,4,openborvariant("hole_z")+11,rgbcolor(18,9,24),6);
        }
        if(rx> -80 && rx<944){
            changedrawmethod(NULL(),"enabled",1);
            changedrawmethod(NULL(),"table",getentityproperty(actor,"colourmap"));
            changedrawmethod(NULL(),"scalex",size);
            changedrawmethod(NULL(),"scaley",size);
            changedrawmethod(NULL(),"flipx",!left);
            riverArt(30+frame,label,rx+(left ? -1 : 1)*trunc(ox*size/256),ry+dy-trunc(oy*size/256),316);
            changedrawmethod(NULL(),"reset",1);
        }
        return 1;
    }
    if(age<0)return 1;
    int pose=0;
    int zoom=768;
    int px=left ? 144 : 720;
    int py=610;
    int layer=openborvariant("hole_z")+156;
    if(age<240)py+=trunc(215*(240-age)/240.0);
    if(age>=450 && age<1170){
        pose=1;
        float p=(age-450)/720.0;
        zoom=trunc(256+512*(1-p)*(1-p));
        px+=trunc((tx-px)*p);
        py=trunc(610+(tz-610)*p-198*4*p*(1-p));
    }
    if(age>=1170){
        pose=2;
        zoom=kind ? 200 : 192; // Match helmet and shoulder proportions to idle.
        px=tx;
        py=tz;
        layer=tz;
    }
    if(age>=900){
        int radius=age<1170 ? 9+(age-900)/16 : 26;
        drawbox(tx-radius,tz+dy-2,radius*2,4,openborvariant("hole_z")+11,rgbcolor(18,9,24),6);
    }
    int feet=kind ? 131 : 132;
    if(pose!=1)feet=kind ? (pose==0 ? 152 : 145) : 143;
    int half=trunc(80*zoom/256);
    int id=kind+pose;
    // Stand directly in the real idle pose, with its native anchor.
    if(age>=1390){
        int anchor=44;
        int foot=kind ? 118 : 125;
        changedrawmethod(NULL(),"reset",1);
        changedrawmethod(NULL(),"enabled",1);
        changedrawmethod(NULL(),"table",getentityproperty(actor,"colourmap"));
        changedrawmethod(NULL(),"flipx",!left);
        riverArt(kind ? 35 : 34,"",left ? px-anchor : px+anchor,py+dy-foot,layer);
        changedrawmethod(NULL(),"reset",1);
        return 1;
    }
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"scalex",zoom);
    changedrawmethod(NULL(),"scaley",zoom);
    changedrawmethod(NULL(),"flipx",!left);
    riverArt(18+id,"guard"+id,left ? px-half : px+half,py+dy-trunc(feet*zoom/256),layer);
    changedrawmethod(NULL(),"reset",1);
    return 1;
}

void riverCrew(int ms,int dy,int sway,int bob)
{
    int i;
    for(i=0;i<openborvariant("ent_max");i++){
        void actor=getentity(i);
        if(actor==NULL() || !getentityproperty(actor,"exists"))continue;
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
        if(lane<375)lane=375;
        if(lane>436)lane=436;
        float x=localX+sway;
        float z=lane+bob;
        if(item){
            if(localX<224)x=224+sway;
            if(localX>640)x=640+sway;
            if(x!=oldX || z!=oldZ)changeentityproperty(actor,"position",x,z,a);
            continue;
        }
        if(enemy && getentityvar(actor,"boarding")==NULL()){
            int total=getlocalvar("crew");
            if(total==NULL())total=0;
            int order=total<2 ? total : (total-2)%3;
            int left=x<432;
            int distance=order==2 ? 342 : 246;
            int start=ms+order*510;
            if(total<2)start+=600;
            if(getentityproperty(actor,"defaultname")=="sticksoldier"){
                start=ms+1250;
                void ferry=getlocalvar("ferryCount");
                if(ferry==NULL())ferry=0;
                setlocalvar("ferryStart"+ferry,start);
                setlocalvar("ferryLeft"+ferry,left);
                setlocalvar("ferryCount",ferry+1);
            }
            setentityvar(actor,"boarding",start);
            setentityvar(actor,"lane",lane);
            setentityvar(actor,"side",left);
            setentityvar(actor,"deckX",left ? distance : 864-distance);
            setentityvar(actor,"staff",getentityproperty(actor,"defaultname")=="sticksoldier");
            protectBoarding(actor);
            setlocalvar("crew",total+1);
            if(total+1==RAFT_CREW_COUNT)setlocalvar("dock",ms);
        }
        if(enemy && getentityvar(actor,"boarding")!=-1){
            int waiting=getentityvar(actor,"ready")==NULL();
            if(riverBoard(actor,ms,dy,sway,bob))continue;
            if(waiting)continue;
        }
        int edge=200-trunc((lane-375)*0.28);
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

// The off-screen endlevel anchor suppresses native automatic completion.
// Finish only after the last group has spawned and combat has ended.
int raftCleared()
{
    int i;
    int playerAlive=0;
    for(i=0;i<openborvariant("ent_max");i++){
        void actor=getentity(i);
        if(actor==NULL() || !getentityproperty(actor,"exists"))continue;
        int type=getentityproperty(actor,"type");
        if(getentityproperty(actor,"dead") || getentityproperty(actor,"health")<=0)continue;
        if(type==openborconstant("TYPE_ENEMY"))return 0;
        if(type==openborconstant("TYPE_PLAYER"))playerAlive=1;
    }
    return playerAlive;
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
        if(progress>RAFT_DOCK_MS)progress=RAFT_DOCK_MS;
        travel=trunc((dock+progress*(1.0-progress/(2.0*RAFT_DOCK_MS)))*0.095);
    }
    riverArt(1,"sky",0,dy,layer);
    riverStar(13,8+dy,ms,layer);
    riverStar(15,60+dy,ms,layer);
    riverStar(41,19+dy,ms,layer);
    riverStar(74,45+dy,ms,layer);
    riverStar(82,85+dy,ms,layer);
    riverStar(122,32+dy,ms,layer);
    riverStar(133,9+dy,ms,layer);
    riverStar(167,78+dy,ms,layer);
    riverStar(208,47+dy,ms,layer);
    riverStar(248,9+dy,ms,layer);
    riverStar(272,25+dy,ms,layer);
    riverStar(288,93+dy,ms,layer);
    riverStar(331,47+dy,ms,layer);
    riverStar(370,16+dy,ms,layer);
    riverStar(382,67+dy,ms,layer);
    riverStar(402,39+dy,ms,layer);
    riverStar(441,68+dy,ms,layer);
    riverStar(488,24+dy,ms,layer);
    riverStar(497,93+dy,ms,layer);
    riverStar(518,43+dy,ms,layer);
    riverStar(531,5+dy,ms,layer);
    riverStar(565,57+dy,ms,layer);
    riverStar(565,13+dy,ms,layer);
    riverStar(602,34+dy,ms,layer);
    riverStar(676,11+dy,ms,layer);
    riverStar(717,27+dy,ms,layer);
    riverStar(727,42+dy,ms,layer);
    riverStar(754,8+dy,ms,layer);
    riverStar(780,64+dy,ms,layer);
    riverStar(814,24+dy,ms,layer);
    riverStar(831,5+dy,ms,layer);
    riverStar(857,43+dy,ms,layer);
    for(i=0;i<4;i++)riverArt(2+i,"cloud"+i,((i*351+trunc(ms*0.013))%1250)-360,32+i*31+dy,layer+1);
    for(i=0;i<7;i++){
        int group=i>=4;
        int bx=(320+group*352+i*36+trunc(ms*(0.058+group*0.014)))%1280-160;
        int by=38+group*24+(i*17)%31+trunc(8*sin(ms*0.055+i*39))+dy;
        if(bx<864 && bx> -25){
            int wing=(trunc(ms*0.011)+i*2)%6;
            riverArt(24+wing,"",bx,by,layer+1);
        }
    }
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
    float motion=1.0-progress/(RAFT_DOCK_MS*1.0);
    int bob=trunc(motion*(2.4*sin(ms*0.29)+1.4*sin(ms*0.52)));
    int sway=trunc(motion*4*sin(ms*0.14));
    if(!openborvariant("game_paused"))riverCrew(ms,dy,sway,bob);
    else{
        for(i=0;i<openborvariant("ent_max");i++){
            void guard=getentity(i);
            if(guard!=NULL() && getentityproperty(guard,"exists"))riverBoard(guard,ms,dy,sway,bob);
        }
    }
    riverFerries(ms,dy,layer);
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"scalex",179);
    changedrawmethod(NULL(),"scaley",179);
    riverArt(0,"deck",167+sway,354+dy+bob,layer+9);
    changedrawmethod(NULL(),"reset",1);
    for(i=0;i<96;i++){
        int px=(i*179+1850-trunc(ms*0.28)%920)%920-28;
        int py=291+(i*79)%197+dy;
        drawbox(px,py,4+i%23,1,layer+7,rgbcolor(57,105,126),1);
    }
    for(i=0;i<140;i++){
        int side=i%2;
        int phase=(ms+i*127)%540;
        int y=(i*43)%96;
        int edge=201-y/3-phase/10;
        int x=(side ? 864-edge : edge)+sway;
        int h=trunc((8+i%22)*sin(phase/3.0));
        drawbox(x,363+y+dy+bob-h,1+i%3,2,layer+10,rgbcolor(120,196,233),1);
        drawbox(x-5,364+y+dy+bob,6+i%10,2,layer+8,rgbcolor(86,144,177),1);
    }
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"alpha",1);
    for(i=0;i<8;i++){
        int spray=i%4;
        int right=i>=4;
        int foam=trunc(ms/88+i*1.7)%6;
        int fx=195-spray*9;
        changedrawmethod(NULL(),"scalex",74+spray*5);
        changedrawmethod(NULL(),"scaley",53+spray*6);
        riverArt(11+foam,"",sway+(right ? 864-fx : fx)-34,346+spray*23+dy+bob,layer+10);
    }
    changedrawmethod(NULL(),"reset",1);
    if(progress>0){
        int dockX=1210-trunc(progress*0.101);
        changedrawmethod(NULL(),"enabled",1);
        changedrawmethod(NULL(),"flipx",1);
        riverArt(10,"quay",dockX,316+dy,layer+7);
        changedrawmethod(NULL(),"alpha",6);
        riverArt(17,"quayWet",dockX,316+dy,layer+8);
        changedrawmethod(NULL(),"reset",1);
        if(dockX<864)riverArt(10,"quay",dockX,316+dy,layer+7);
    }
    if(!openborvariant("game_paused") && dock!=NULL() &&
       ms-dock>=RAFT_DOCK_MS+RAFT_DOCK_HOLD_MS &&
       getlocalvar("raftFinished")==NULL() && raftCleared()){
        setlocalvar("raftFinished",1);
        finishlevel();
    }
}

void ondestroy()
{
    int i;
    for(i=0;i<=35;i++){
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

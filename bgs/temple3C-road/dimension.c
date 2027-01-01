// Another Dimension. Distances are world pixels on a moving causeway.
void dimensionArt(int slot,void path,int x,int y,int layer){
    void art=getlocalvar(slot);
    if(art==NULL()){
        art=loadsprite("data/"+path+".png");
        if(art==NULL())return;
        setlocalvar(slot,art);
    }
    drawsprite(art,x,y,layer);
}

void stoneSlice(int x,int y,int w,int h,int sx,int sy,int layer){
    int l=x;int r=x+w;int top=y;int bot=y+h;
    if(l<0)l=0;
    if(top<0)top=0;
    if(r>864)r=864;
    if(bot>486)bot=486;
    if(r<=l || bot<=top)return;
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"clip",l,top,r-l,bot-top);
    dimensionArt(0,"bgs/temple3D-boss/gemini-illusion-hall",x-sx,y-sy,layer);
    changedrawmethod(NULL(),"reset",1);
}

void rift(int x,int y,int ms,int layer){
    int n;
    for(n=0;n<340;n++){
        int r=(n*89-ms/9)%202;
        if(r<0)r+=202;
        int angle=ms/11+72*(n%5)+r*2+n%9;
        int px=x+trunc((25+r)*cos(angle)*0.82);
        int py=y+trunc((25+r)*sin(angle));
        int v=220-r;
        if(n%3==0){
            int k;
            for(k=1;k<5;k++){
                int tx=x+trunc((25+r+k)*cos(angle+k*2)*0.82);
                int ty=y+trunc((25+r+k)*sin(angle+k*2));
                drawbox(tx,ty,3,2,layer,rgbcolor(v/4,v/7,v/2),1);
            }
        }
        drawbox(px-3,py-2,7,5,layer,rgbcolor(v/5,v/10,v/3),1);
        drawbox(px,py,n%4+1,2,layer+1,rgbcolor(v*2/3,v/2,v),1);
    }
    for(n=0;n<90;n++){
        int a=n*4+ms/7;
        drawbox(x+trunc(21*cos(a)),y+trunc(26*sin(a)),3,3,layer+2,rgbcolor(139,160,240),1);
    }
}

int gapAt(int d){
    if(d==1120 || d==2016 || d==3808 || d==4592 || d==6496 || d==7616)return 1;
    return 0;
}

void dimensionRoad(int ms,int travel,int dx,int dy,int layer,int vision){
    int i;
    if(ms<5000){
        for(i=0;i<18;i++){
            int t=ms-2150-(i*137)%1200;
            if(t<0)t=0;
            int rise=t*t/3000;
            stoneSlice(i*48+dx-t/15,dy-rise,48,305,168+i*48,0,layer+2);
        }
    }
    if(ms>2650){
        int vx=35;
        if(ms<5100)vx-=(5100-ms)/10;
        rift(vx+dx,231+dy,ms,layer+3);
        for(i=0;i<7;i++){
            int pos=(i*311+trunc(ms*0.048))%1160;
            int h=43+(i*79)%96;
            int y=24+trunc(37*sin(i*68+ms*0.047))+i*24;
            int sx=1000-pos+dx;
            int part;
            // Uneven fracture faces, with fluting continuous across the breaks.
            for(part=0;part<7;part++){
                int cut=(i*17+part*11+part*part)%19;
                int drop=(part*7+i*13)%14;
                stoneSlice(sx+part*7,y+dy+cut,7,h-cut-drop,172+part*7,72+cut,layer+1);
                drawbox(sx+part*7,y+dy+cut,7,2,layer+2,rgbcolor(61,101,119),1);
            }
        }
    }
    int start=travel/112;
    for(i=start;i<=start+8;i++){
        int d=i*112;
        int x=d-travel+dx;
        if(gapAt(d))continue;
        int hidden=(d>=6048 && d<7392 && (i%4==0 || i%4==1));
        int lit=vision || (ms%3000)<1550;
        int y=305+dy;
        if(!hidden || lit){
            stoneSlice(x,y,112,148,290+i%5*112,305,layer+5);
            stoneSlice(x,y+148,112,28,400+i%3*112,42,layer+4);
            drawbox(x,y+148,112,2,layer+6,rgbcolor(65,103,166),1);
        }else{
            int k;for(k=0;k<8;k++)drawbox(x+k*14,y+145,4,2,layer+5,rgbcolor(116,147,217),1);
        }
        if(gapAt(d+112) || gapAt(d-112)){
            int edge=x;
            if(gapAt(d+112))edge+=109;
            drawbox(edge,y,3,148,layer+7,rgbcolor(209,85,32),1);
        }
    }
    for(i=0;i<25;i++){
        int u=(ms/4+i*59)%1240;
        int px=1110-u;
        int py=245+trunc((107-i%6*41)*sin(i*70+ms*0.09));
        dimensionArt(1+i%6,"bgs/temple3D-boss/ground-pebbles/pebble-"+(i%6),px,py,layer+4);
    }
}

void strike(void hero,int ms,int amount,int rescue){
    if((getentityvar(hero,"riftGrace")!=NULL() && ms<getentityvar(hero,"riftGrace")) || getentityproperty(hero,"health")<=0)return;
    setentityvar(hero,"riftGrace",ms+1700);
    int z=trunc(getentityproperty(hero,"z"));
    if(rescue){
        changeentityproperty(hero,"position",rescue,z,0);
        changeentityproperty(hero,"velocity",0,0,0);
    }
    damageentity(hero,hero,amount,0,openborconstant("ATK_NORMAL"));
}

// The hole moves with its slab. Keep the fighter inside it until below the screen.
void fallThrough(void hero,int ms,int travel){
    int elapsed=ms-getentityvar(hero,"gapStart");
    int slab=getentityvar(hero,"gapSlab");
    int z=getentityvar(hero,"gapLane");
    if(elapsed<790){
        int offset=getentityvar(hero,"gapEdge");
        if(elapsed<200)offset=offset*(200-elapsed)/200;
        else offset=0;
        int x=slab+56+offset-travel;
        float depth=elapsed*elapsed*0.00072;
        changeentityproperty(hero,"velocity",0,0,0);
        // Native ground clamps negative altitudes. Render the falling pose
        // below the deck, keeping its hitbox away from the playable lane.
        changeentityproperty(hero,"position",x,z,900);
        void sprite=getentityproperty(hero,"sprite");
        if(sprite!=NULL() && z+depth<685){
            int left=slab-travel+openborvariant("gfx_x_offset");
            int right=left+112;
            int top=305+openborvariant("gfx_y_offset");
            if(left<0)left=0;
            if(right>864)right=864;
            int px=x+openborvariant("gfx_x_offset");
            int py=z+trunc(depth)+openborvariant("gfx_y_offset");
            changedrawmethod(NULL(),"enabled",1);
            changedrawmethod(NULL(),"flipx",!getentityproperty(hero,"direction"));
            changedrawmethod(NULL(),"table",getentityproperty(hero,"colourmap"));
            changedrawmethod(NULL(),"clip",0,0,864,top);
            drawsprite(sprite,px,py,z);
            if(right>left){
                changedrawmethod(NULL(),"clip",left,top,right-left,486-top);
                drawsprite(sprite,px,py,z);
            }
            changedrawmethod(NULL(),"reset",1);
        }
        return;
    }
    setentityvar(hero,"gapStart",NULL());
    changeentityproperty(hero,"noaicontrol",0);
    changeentityproperty(hero,"velocity",0,0,0);
    // Hand the fall to OpenBOR below the pit threshold. It owns lives and continues.
    changeentityproperty(hero,"base",-600);
    changeentityproperty(hero,"position",slab+56-travel,z,-450);
    setlocalvar("hint",ms+2600);
}

int riftEntering(void actor){
    int anim=getentityproperty(actor,"animationid");
    return anim==openborconstant("ANI_SPAWN") || anim==openborconstant("ANI_RESPAWN");
}

void meteor(int ms,int travel,int layer,int paused){
    int i;
    for(i=0;i<6;i++){
        int target=1620+i*1120;
        if(i==1)target=3180;
        int age=(travel-target)*6;
        if(age< -1450 || age>440)continue;
        int x=280+(i*163)%410;
        int z=351+(i*37)%77;
        int j;
        if(age<0){
            for(j=0;j<44;j++){
                int a=j*360/44+ms/5;
                drawbox(x+trunc(61*cos(a)),z+trunc(26*sin(a)),4,2,layer+8,rgbcolor(252,103,45),1);
            }
            int px=x-age/3;int py=z+age/2;
            for(j=1;j<=14;j++)drawbox(px+j*5-15,py-j*8-15,32-j*2,32-j*2,layer+9,rgbcolor(112-j*6,49-j*3,15),1);
            changedrawmethod(NULL(),"enabled",1);
            changedrawmethod(NULL(),"scalex",960);
            changedrawmethod(NULL(),"scaley",960);
            dimensionArt(4,"bgs/temple3D-boss/ground-pebbles/pebble-3",px-18,py-14,layer+10);
            changedrawmethod(NULL(),"reset",1);
        }else{
            if(getlocalvar("hitRock")!=target){
                setlocalvar("hitRock",target);
                void rock=getlocalvar("crack");
                if(rock!=NULL() && rock>=0)playsample(rock,0,65,65,118,0);
            }
            for(j=0;j<34;j++){
                int a=j*137;
                int r=age/3;
                drawbox(x+trunc(r*cos(a)),z+trunc(r*sin(a))-r/2,4,4,layer+10,rgbcolor(250-age/2,132-age/4,38),1);
            }
            if(age<110 && !paused){
                for(j=0;j<4;j++){
                    void hero=getplayerproperty(j,"entity");
                    // OpenBOR evaluates both sides of ||, even for empty player slots.
                    if(hero==NULL())continue;
                    if(getentityproperty(hero,"dead") || riftEntering(hero) || getentityvar(hero,"gapStart")!=NULL() || getentityproperty(hero,"a")>20)continue;
                    float a=(getentityproperty(hero,"x")-x)/61.0;
                    float b=(getentityproperty(hero,"z")-z)/26.0;
                    if(a*a+b*b<1)strike(hero,ms,10,0);
                }
            }
        }
    }
}

void main(){
    int now=trunc(openborvariant("elapsed_time")*1000.0/openborvariant("game_speed"));
    int paused=openborvariant("game_paused");
    if(paused)return;
    int layer=openborvariant("hole_z")+4;
    int dx=openborvariant("gfx_x_offset");
    int dy=openborvariant("gfx_y_offset");
    int fr=getglobalvar("ui_lang")==1;
    int i;int live=0;int ready=0;int vision=0;
    for(i=0;i<4;i++){
        void p=getplayerproperty(i,"entity");
        if(p==NULL())continue;
        if(getentityproperty(p,"dead"))continue;
        live++;
        if(!riftEntering(p))ready++;
        if(playerkeys(i,0,"attack4"))vision=1;
    }
    if(getlocalvar("origin")==NULL()){
        if(!live){
            stoneSlice(dx,dy,864,486,168,0,layer);
            return;
        }
        setlocalvar("origin",now);
        setlocalvar("last",now);
        setlocalvar("road",0);
        setlocalvar("resume",0);
        setlocalvar("hint",0);
        setlocalvar("wave",0);
        int sound=loadsample("data/chars/gemini/sounds/01-dimension.wav");
        setlocalvar("voice",sound);
        if(sound>=0)playsample(sound,0,100,100,100,0);
    }
    int ms=now-getlocalvar("origin");
    if(ms>=2100 && !getlocalvar("cracked")){
        setlocalvar("cracked",1);
        int crack=loadsample("data/chars/misc/statue_taureau/stone_break.wav");
        setlocalvar("crack",crack);
        if(crack>=0)playsample(crack,0,80,80,78,0);
    }
    int dt=now-getlocalvar("last");
    setlocalvar("last",now);
    if(dt<0 || paused || !live)dt=0;
    if(dt>100)dt=100;
    int wave=getlocalvar("wave");
    int fighting=wave==1 || wave==3;
    int road=getlocalvar("road");
    int enemies=0;
    if(fighting){
        for(i=0;i<openborvariant("ent_max");i++){
            void e=getentity(i);
            if(e==NULL())continue;
            if(getentityproperty(e,"type")==openborconstant("TYPE_ENEMY") && getentityproperty(e,"health")>0)enemies++;
        }
        if(!enemies && !paused && ms>getlocalvar("fightAt")+1000){
            setlocalvar("wave",wave+1);
            setlocalvar("resume",ms+1700);
        }
    }
    int moving=ready>0 && ms>4800 && !fighting && ms>=getlocalvar("resume") && road<50400;
    if(moving){
        road+=dt;
        if(road>50400)road=50400;
        setlocalvar("road",road);
    }
    int travel=road/6;
    if(!paused && ((wave==0 && travel>=2688) || (wave==2 && travel>=5376))){
        for(i=0;i<live+1;i++){
            clearspawnentry();
            setspawnentry("name",i%2 ? "sticksoldier" : "soldier_basic");
            setspawnentry("coords",670+i*32,348+(i*45)%88,100+i*26);
            setspawnentry("flip",1);
            spawn();
        }
        setlocalvar("wave",wave+1);
        setlocalvar("fightAt",ms);
    }
    changelayerproperty("bglayer",0,"xoffset",-(trunc(ms*0.016)+travel/5)%1200);
    changedrawmethod(NULL(),"reset",1);
    dimensionRoad(ms,travel,dx,dy,layer,vision);
    meteor(ms,travel,layer,paused);
    for(i=0;i<4;i++){
        void hero=getplayerproperty(i,"entity");
        if(hero==NULL())continue;
        if(getentityproperty(hero,"dead"))continue;
        if(getentityvar(hero,"gapStart")!=NULL()){
            fallThrough(hero,ms,travel);
            continue;
        }
        // A teammate can keep the road moving during this player's respawn.
        if(riftEntering(hero)){
            setentityvar(hero,"riftSpawn",1);
            continue;
        }
        if(getentityvar(hero,"riftSpawn")){
            setentityvar(hero,"riftSpawn",NULL());
            int landing=trunc(getentityproperty(hero,"x"))+travel;
            if(gapAt(landing/112*112) || gapAt((landing+60)/112*112)){
                int safeX=(landing+60)/112*112+168-travel;
                changeentityproperty(hero,"position",safeX,getentityproperty(hero,"z"),0);
            }
        }
        if(!moving || dt<=0)continue;
        float x=getentityproperty(hero,"x");
        float z=getentityproperty(hero,"z");
        float a=getentityproperty(hero,"a");
        if(a<=0){
            x-=dt*0.095;
            changeentityproperty(hero,"position",x,z,a);
            int slab=trunc(x+travel)/112*112;
            if(gapAt(slab)){
                setentityvar(hero,"gapStart",ms);
                setentityvar(hero,"gapSlab",slab);
                setentityvar(hero,"gapLane",trunc(z));
                setentityvar(hero,"gapEdge",trunc(x)+travel-slab-56);
                changeentityproperty(hero,"noaicontrol",1);
                changeentityproperty(hero,"position",x,z,900);
                changeentityproperty(hero,"animation",openborconstant("ANI_JUMP"),1);
                fallThrough(hero,ms,travel);
            }else if(x<55){
                int safe=slab+168-travel;
                if(safe<155)safe=255;
                if(safe>825)safe=slab-56-travel;
                if(gapAt((safe+travel)/112*112))safe+=112;
                strike(hero,ms,12,safe);
                setlocalvar("hint",ms+2600);
            }
        }
    }
    void msg="";
    if(ms<3000)msg="ANOTHER DIMENSION";
    else if(ms<7200)msg=fr ? "Fuyez le vortex vers la droite !" : "Escape the vortex! Move right!";
    else if(fighting)msg=fr ? "Brisez les illusions !" : "Defeat the illusions!";
    else if(road>=50400){
        rift(765,303,ms,layer+8);
        msg=fr ? "Rejoignez le portail a droite !" : "Reach the portal on the right!";
        for(i=0;i<4;i++){
            void runner=getplayerproperty(i,"entity");
            if(runner==NULL())continue;
            if(!getentityproperty(runner,"dead") && getentityproperty(runner,"x")>=740 && !paused && !getlocalvar("done")){
                setlocalvar("done",1);
                finishlevel();
            }
        }
    }
    else if(ms<getlocalvar("hint"))msg=fr ? "Athena : sautez entre les bords dores !" : "Athena: Jump between the golden edges!";
    else if(travel>=5200 && travel<7200)msg=fr ? "Maintenez Cosmos pour voir le chemin." : "Hold Cosmos to see the path.";
    else if(travel<1100)msg=fr ? "Sautez par-dessus la faille !" : "Jump over the rift!";
    if(msg!=""){
        int w=strwidth(msg,0);
        drawbox(420-w/2,125,w+24,22,8998,rgbcolor(10,4,36),6);
        drawstring(432-w/2,131,0,msg,8999);
    }
    if(ms>4800){
        drawbox(278,470,308,5,8996,rgbcolor(10,7,33),0);
        drawbox(280,471,1+travel*303/8400,3,8997,rgbcolor(139,165,251),0);
        drawbox(280+travel*303/8400,469,3,7,8998,rgbcolor(255,215,95),0);
    }
}

void ondestroy(){
    int i;
    for(i=0;i<=6;i++){
        void art=getlocalvar(i);
        if(art!=NULL())free(art);
    }
    void crack=getlocalvar("crack");
    if(crack!=NULL() && crack>=0)unloadsample(crack);
    void sound=getlocalvar("voice");
    if(sound!=NULL() && sound>=0)unloadsample(sound);
}


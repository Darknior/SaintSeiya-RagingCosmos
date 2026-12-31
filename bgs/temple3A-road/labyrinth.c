// Gemini: one room folds back on itself. One shared answer for the party.
int gateX(int n){
    if(n==0)return 284;
    if(n==1)return 600;
    return 914;
}

void mazeLight(int slot,int x,int y,int layer){
    void art=getlocalvar(slot);
    if(art==NULL()){
        void name="halo-"+slot;
        if(slot>=12)name="fire-"+(slot-12);
        art=loadsprite("data/bgs/temple5D-boss/torch-halos/"+name+".png");
        if(art==NULL())return;
        setlocalvar(slot,art);
    }
    drawsprite(art,x,y,layer);
}

void gates(int ms,int phase,int answer,int reveal){
    int cx=trunc(openborvariant("xpos"))-openborvariant("gfx_x_offset");
    int dy=openborvariant("gfx_y_offset")-trunc(openborvariant("ypos"));
    int layer=openborvariant("hole_z")+4;
    int i;
    changelayerproperty("bglayer",0,"xoffset",trunc(ms*0.017)%1200-1200);
    if(phase)drawbox(0,0,864,486,layer,rgbcolor(29,0,45),1);
    for(i=0;i<3;i++){
        int x=gateX(i)-cx;
        int y=dy+246+trunc(4*sin(ms*0.16+i*90));
        int lit=phase && i==answer;
        int k;
        if(x< -100 || x>964)continue;
        changedrawmethod(NULL(),"enabled",1);
        changedrawmethod(NULL(),"alpha",1);
        mazeLight((trunc(ms/63)+i*4)%12,x-90,y-61,layer+1);
        mazeLight(12+(trunc(ms/133)+i*3)%8,x-10,y,layer+2);
        changedrawmethod(NULL(),"reset",1);
        // Only a real flame casts a ripple of gold on the marble.
        if(lit){
            for(k=0;k<28;k++){
                int w=trunc((30-k)*(0.65+0.28*sin(ms*0.23+k*73)));
                int v=86-k*3;
                drawbox(x-w,dy+311+k*2,2*w,2,layer+1,rgbcolor(v,v/2,v/7),1);
            }
        }
        for(k=0;k<16;k++){
            int t=(trunc(ms/12)+k*37+i*29)%124;
            int sx=x+trunc((9+t/6)*sin(k*137+ms*0.1));
            int sy=y+41-t;
            drawbox(sx,sy,2,2,layer+2,rgbcolor(158-t,133-t,58),1);
        }
        if(lit && reveal){
            for(k=0;k<80;k++){
                int a=trunc(ms*0.1)+k*9;
                int h=(trunc(ms/7)+k*47)%174;
                int px=x+trunc((33+5*sin(h*5))*sin(a));
                drawbox(px,dy+302-h,2,3,layer+3,rgbcolor(255,201,84),1);
            }
            int top=dy+134+trunc(4*sin(ms*0.22));
            for(k=0;k<12;k++)drawbox(x-12+k,top+k,25-k*2,1,layer+4,rgbcolor(255,210,96),1);
        }
    }
}

void backToStart(){
    int i;

    for(i=0;i<4;i++){
        void hero=getplayerproperty(i,"entity");
        if(hero==NULL() || getentityproperty(hero,"dead"))continue;
        changeentityproperty(hero,"velocity",0,0,0);
        changeentityproperty(hero,"position",95+i*44,364+16*i,0);
        changeentityproperty(hero,"direction",1);
    }
}

// The glass echoes the party for a moment before the reflections step out.
void mirrorRoom(int ms,int age,int paused,int enemies,int fr){
    int cx=trunc(openborvariant("xpos"))-openborvariant("gfx_x_offset");
    int dy=openborvariant("gfx_y_offset")-trunc(openborvariant("ypos"));
    int layer=openborvariant("hole_z")+4;
    int i;
    changelayerproperty("bglayer",0,"xoffset",-(trunc(ms*0.032)%1200));
    drawbox(0,0,864,486,layer,rgbcolor(34,0,65),1);
    for(i=0;i<3;i++){
        int center=gateX(i)-cx;
        int span=i==1 ? 151 : 36;
        int top=i==1 ? 80 : 126;
        int k;
        for(k=0;k<18;k++){
            int y=top+5+(k*37)%(290-top);
            int sx=center-span+5+(k*71+13)%(span*2-10);
            int v=trunc(160*sin(ms*0.16+k*47));
            if(v>0){
                drawbox(sx-2,y+dy,5,1,layer+2,rgbcolor(v/2,v/2,v),1);
                drawbox(sx,y+dy-3,1,7,layer+2,rgbcolor(v/2,v/2,v),1);
            }
        }
        drawbox(center-span,top+dy,span*2,301-top,layer+1,rgbcolor(21,27,73),1);
        for(k=0;k<46;k++){
            int a=k*47+trunc(ms*0.09);
            int x=center+trunc((span-4)*cos(a));
            int h=(302-top)/2;
            int y=dy+top+h+trunc(h*sin(a));
            drawbox(x,y,2,2,layer+2,rgbcolor(128,176,255),1);
        }
    }
    int live=0;
    int made=0;
    int wait=0;
    for(i=0;i<4;i++){
        void hero=getplayerproperty(i,"entity");
        if(hero==NULL() || getentityproperty(hero,"dead"))continue;
        live++;
        int x=864-trunc(getentityproperty(hero,"x"))+2*cx;
        int z=trunc(getentityproperty(hero,"z"));
        if(x<cx+75)x=cx+75;
        if(x>cx+789)x=cx+789;
        if(age>=3200 && age<3930){
            int shard;
            for(shard=0;shard<28;shard++){
                float t=(age-3200)/730.0;
                int ax=x-cx+trunc((52+t*135)*cos(shard*137));
                int ay=z+dy-60+trunc((65+t*110)*sin(shard*137)+130*t*t);
                int l=trunc(8*(1-t));
                if(l>0){
                    drawbox(ax,ay,l,2,z+2,rgbcolor(120,176,248),1);
                    drawbox(ax+1,ay-1,l/2+1,1,z+2,rgbcolor(201,226,255),1);
                }
            }
        }
        if(getlocalvar("twin"+i))continue;
        if(age<3200 || paused){
            wait++;
            void sprite=getentityproperty(hero,"sprite");
            if(sprite==NULL())continue;
            changedrawmethod(NULL(),"enabled",1);
            changedrawmethod(NULL(),"flipx",getentityproperty(hero,"direction"));
            changedrawmethod(NULL(),"table",getentityproperty(hero,"colourmap"));
            changedrawmethod(NULL(),"tintmode",6);
            changedrawmethod(NULL(),"tintcolor",rgbcolor(83,18,161));
            changedrawmethod(NULL(),"alpha",1);
            drawsprite(sprite,x-cx,z+dy-trunc(getentityproperty(hero,"a")),z);
            changedrawmethod(NULL(),"reset",1);
            int j;
            for(j=0;j<52;j++){
                int angle=j*7+trunc(ms*0.14);
                drawbox(x-cx+trunc(61*cos(angle)),z+dy-58+trunc(78*sin(angle)),2,3,z+1,rgbcolor(113,169,255),1);
            }
            continue;
        }
        void model=getentityproperty(hero,"defaultname");
        if(model!="shun" && model!="seiya" && model!="shiryu" && model!="ikki" && model!="hyoga")model="shun";
        clearspawnentry();
        setspawnentry("name","echo_"+model);
        setspawnentry("coords",x,z,0);
        void twin=spawn();
        if(twin==NULL()){
            wait++;
            continue;
        }
        changeentityproperty(twin,"position",x,z,0);
        changeentityproperty(twin,"direction",x<getentityproperty(hero,"x"));
        changeentityproperty(twin,"name",fr ? "Reflet" : "Mirror");
        changedrawmethod(twin,"enabled",1);
        changedrawmethod(twin,"tintmode",6);
        changedrawmethod(twin,"tintcolor",rgbcolor(75,0,137));
        setlocalvar("twin"+i,1);
        made++;
    }
    if(paused)return;
    void msg="";
    if(age<3200)msg=fr ? "LA SALLE DES MIROIRS" : "THE HALL OF MIRRORS";
    else if(age<5300)msg=fr ? "Mon reflet... Il bouge tout seul !" : "My reflection... It moves on its own!";
    if(age>=3200 && age<3500){
        int glow=trunc((3500-age)*0.68);
        drawbox(0,0,864,486,8997,rgbcolor(glow/2,glow/2,glow),1);
    }
    if(!wait && !made && !enemies && live && age>3400){
        if(getlocalvar("victory")==NULL())setlocalvar("victory",ms);
        msg=fr ? "L'illusion est brisee !" : "The illusion is broken!";
        if(ms-getlocalvar("victory")>1900 && !getlocalvar("finished")){
            setlocalvar("finished",1);
            finishlevel();
        }
    }else setlocalvar("victory",NULL());
    if(msg!=""){
        int w=strwidth(msg,0);
        drawbox(420-w/2,450,w+24,24,8998,rgbcolor(9,8,32),6);
        drawstring(432-w/2,457,0,msg,8999);
    }
}

void main(){
    int ms=trunc(openborvariant("elapsed_time")*1000.0/openborvariant("game_speed"));
    int fr=getglobalvar("ui_lang")==1;
    int paused=openborvariant("game_paused");
    if(getlocalvar("answer")==NULL()){
        setlocalvar("answer",(rand()%3+3)%3);
        setlocalvar("phase",0);
        setlocalvar("attempts",0);
        setlocalvar("show",0);
        setlocalvar("since",ms);
        setlocalvar("transition",0);
    }
    int phase=getlocalvar("phase");
    int answer=getlocalvar("answer");
    int age=ms-getlocalvar("since");
    int attempts=getlocalvar("attempts");
    int transition=getlocalvar("transition");
    int i;
    int enemies=0;
    for(i=0;i<openborvariant("ent_max");i++){
        void e=getentity(i);
        if(e!=NULL() && getentityproperty(e,"type")==openborconstant("TYPE_ENEMY") && getentityproperty(e,"health")>0 && !getentityproperty(e,"dead"))enemies++;
    }
    if(phase==2 && !transition){
        mirrorRoom(ms,age,paused,enemies,fr);
        return;
    }
    int choice=0;
    int focus=0;
    int near=-1;
    if(!paused && !transition && !enemies && age>650){
        for(i=0;i<4;i++){
            void hero=getplayerproperty(i,"entity");
            if(hero==NULL() || getentityproperty(hero,"dead"))continue;
            int x=trunc(getentityproperty(hero,"x"));
            int z=trunc(getentityproperty(hero,"z"));
            if(x>=1100)choice=1;
            if(!phase)continue;
            if(playerkeys(i,0,"attack4"))focus=1;
            int n;
            for(n=0;n<3;n++){
                int gap=x-gateX(n);
                if(gap< -52 || gap>52)continue;
                near=n;
                if(z<=333 && playerkeys(i,0,"moveup") && getentityproperty(hero,"a")<3 && !choice){
                    if(n==answer)choice=2;
                    else choice=1;
                }
            }
        }
        if(!focus)setlocalvar("charge",NULL());
        else{
            if(getlocalvar("charge")==NULL())setlocalvar("charge",ms);
            if(ms-getlocalvar("charge")>=2000)setlocalvar("show",ms+5000);
        }
        if(choice){
            setlocalvar("transition",choice);
            setlocalvar("fade",ms);
        }
    }
    int help=age>=18000 || attempts>=2;
    int reveal=help || ms<getlocalvar("show");
    gates(ms,phase,answer,reveal);
    if(paused)return;
    if(phase && reveal && !transition){
        int target=gateX(answer)-trunc(openborvariant("xpos"));
        if(target<26 || target>838){
            int side=target<26 ? 1 : -1;
            int edge=target<26 ? 12 : 852;
            int j;
            for(j=0;j<13;j++)drawbox(edge+side*j,259-j,2,2*j+1,8997,rgbcolor(255,215,95),1);
        }
    }
    if(transition){
        int delta=ms-getlocalvar("fade");
        int strength=trunc(delta*255/370);
        if(delta>=370){
            if(transition==1 || transition==2){
                backToStart();
                if(phase)setlocalvar("attempts",attempts+1);
                setlocalvar("phase",transition==2 ? 2 : 1);
                setlocalvar("since",ms);
                setlocalvar("charge",NULL());
                setlocalvar("transition",3);
            }
            if(transition==3 && openborvariant("xpos")>2 && ms-getlocalvar("since")<1000){
                setlocalvar("fade",ms-370);
                strength=255;
            }else strength=510-strength;
        }
        if(strength<=0)setlocalvar("transition",0);
        else drawbox(0,0,864,486,9000,rgbcolor(strength*3/4,strength*2/3,strength),1);
        return;
    }
    void msg="";
    if(enemies){
        if(age<4300)msg=fr ? "LE LABYRINTHE DES GEMEAUX" : "THE GEMINI LABYRINTH";
    }else if(!phase)msg=fr ? "Avancez vers la droite >>" : "Keep moving right >>";
    else if(help)msg=fr ? "Athena : Suivez la lueur doree. Haut pour entrer." : "Athena: Follow the golden light. Press Up to enter.";
    else if(reveal)msg=fr ? "La vraie porte ! Haut pour entrer." : "The true gate! Press Up to enter.";
    else if(focus)msg=fr ? "Concentrez votre Cosmos..." : "Focus your Cosmos...";
    else if(age<3900)msg=fr ? "Encore cette salle... Une illusion ?" : "The same hall again... An illusion?";
    else if(near>=0)msg=fr ? "Haut pour entrer. Observez les reflets..." : "Press Up to enter. Watch the reflections...";
    else msg=fr ? "Maintenez Cosmos 2 s pour voir la vraie porte." : "Hold Cosmos for 2 s to reveal the true gate.";
    if(msg!=""){
        int w=strwidth(msg,0);
        drawbox(420-w/2,450,w+24,24,8998,rgbcolor(9,8,32),6);
        drawstring(432-w/2,457,0,msg,8999);
    }
}

void ondestroy(){
    int i;
    for(i=0;i<20;i++){
        void art=getlocalvar(i);
        if(art!=NULL())free(art);
    }
}


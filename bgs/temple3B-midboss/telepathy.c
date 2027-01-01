// Asterion projects two false signals through the side doors.
void main(){
    if(openborvariant("game_paused"))return;
    int ms=trunc(openborvariant("elapsed_time")*1000.0/openborvariant("game_speed"));
    int dx=openborvariant("gfx_x_offset");
    int dy=openborvariant("gfx_y_offset");
    int layer=openborvariant("hole_z")+4;
    void hall=getlocalvar("hall");
    if(hall==NULL()){
        hall=loadsprite("data/bgs/temple3D-boss/gemini-illusion-hall.png");
        setlocalvar("hall",hall);
    }
    changelayerproperty("bglayer",0,"xoffset",trunc(ms*0.022)%1200-1200);
    changedrawmethod(NULL(),"reset",1);
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"alpha",0);
    drawsprite(hall,dx-168,dy,layer);
    changedrawmethod(NULL(),"reset",1);
    int i;int j;
    void boss=NULL();
    for(i=0;i<openborvariant("ent_max");i++){
        void e=getentity(i);
        if(e!=NULL() && getentityproperty(e,"defaultname")=="asterion" && getentityproperty(e,"health")>0){
            boss=e;
            break;
        }
    }
    if(boss==NULL()){
        if(!getlocalvar("seen") || getlocalvar("done"))return;
        if(getlocalvar("fallen")==NULL())setlocalvar("fallen",ms);
        int age=ms-getlocalvar("fallen");
        for(j=0;j<110;j++){
            int radius=(j*31+age/8)%104;
            int angle=j*120+radius*3+age/5;
            drawbox(432+trunc(radius*cos(angle)),198+trunc(radius*sin(angle)),3,2,layer+3,rgbcolor(120,74,236),1);
        }
        if(age>3300){
            setlocalvar("done",1);
            finishlevel();
        }
        return;
    }
    setlocalvar("seen",1);
    int x=trunc(getentityproperty(boss,"x"))+dx;
    int y=trunc(getentityproperty(boss,"z")-getentityproperty(boss,"a"))+dy;
    int pulse=ms%6500;
    for(i=0;i<2;i++){
        int px=dx+119+i*625;
        int py=dy+289+trunc(6*sin(ms*0.12+180*i));
        void sprite=getentityproperty(boss,"sprite");
        if(sprite!=NULL()){
            changedrawmethod(NULL(),"enabled",1);
            changedrawmethod(NULL(),"alpha",1);
            changedrawmethod(NULL(),"flipx",i);
            changedrawmethod(NULL(),"table",getentityproperty(boss,"colourmap"));
            changedrawmethod(NULL(),"tintmode",6);
            changedrawmethod(NULL(),"tintcolor",rgbcolor(65,32,151));
            drawsprite(sprite,px,py,layer+1);
            changedrawmethod(NULL(),"reset",1);
        }
        for(j=0;j<44;j++){
            int t=(j*31+ms/6)%220;
            int a=j*47+ms/10;
            drawbox(px+trunc(31*sin(a)),dy+301-t,2,2,layer+2,rgbcolor(75,117,220),1);
            if(pulse<1800){
                float f=(pulse+j*29)%1200/1200.0;
                int ax=trunc(px+(x-px)*f);
                int ay=trunc(py-60+(y-py-40)*f-60*sin(f*180)+5*cos(a));
                drawbox(ax,ay,3,2,layer+3,rgbcolor(140,90,240),1);
            }
        }
    }
    if(ms<3300){
        void caption=getglobalvar("ui_lang")==1 ? "ASTERION  -  Le lecteur de pensees" : "ASTERION  -  The mind reader";
        drawstring(432-strwidth(caption,0)/2,129,0,caption,8999);
    }
}

void ondestroy(){
    void hall=getlocalvar("hall");
    if(hall!=NULL())free(hall);
}

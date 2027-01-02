// The combat model stays hidden while the visible guard crosses the stairs.
// Depth grows with the foot position, so players can pass in front naturally.
void drawTempleExit(void guard,int ms,int temple)
{
    void start=getentityvar(guard,"doorStart");
    if(start==NULL() || ms<start || getentityvar(guard,"doorLanded") || getentityproperty(guard,"dead"))return;
    setlocalvar("doorLastDraw",ms);
    int side=getentityvar(guard,"doorSide");
    int duration=getentityvar(guard,"doorDuration");
    int age=ms-start;
    if(age>duration)age=duration;
    int endX=getentityvar(guard,"doorX");
    int endZ=getentityvar(guard,"doorZ");
    int height=temple==11 ? 49 : 0;
    int origin=9732;
    int sill=189;
    int bottom=247;
    int width=79;
    int size=99;
    int stairs=1010;
    if(temple==2){
        origin=1549+side*22;
        sill=284;
        bottom=395;
        width=67;
        size=151;
        stairs=1230;
    }else if(temple==11){
        origin=8330;
        sill=198;
        bottom=322;
        width=60;
        size=86;
        stairs=1390;
    }
    int x;
    int y;
    int zoom;
    int footX=origin+side*width;
    if(age<stairs){
        float p=age*1.0/stairs;
        float depth=p*(0.6+0.4*p);
        x=origin+trunc(side*width*p*p);
        y=sill+trunc((bottom-sill)*depth);
        zoom=size+trunc((222-size)*depth);
    }else{
        float q=(age-stairs)*1.0/(duration-stairs);
        float walk=q*(1.4-0.4*q);
        x=footX+trunc((endX-footX)*walk);
        y=bottom+trunc((endZ-height-bottom)*walk);
        zoom=222+trunc(34*walk);
    }
    int frame=trunc(age/72.0)%8;
    int anchor=34;
    int feet=114;
    int flip=0;
    void file="door/run-"+frame;
    if(age>=stairs){
        int step=trunc((age-stairs)/88.0)%8;
        frame=step;
        if(step==3 || step==5)frame=4;
        if(step==4)frame=5;
        if(step==6)frame=3;
        if(step==7)frame=1;
        flip=side<0;
        if(duration-age<95){
            flip=endX>=openborvariant("xpos")+432;
            frame=0;
        }
        anchor=30;
        feet=122;
        file="rc-step"+frame;
        frame+=8;
    }
    void key="doorArt"+frame;
    void art=getlocalvar(key);
    if(art==NULL()){
        art=loadsprite("data/chars/guards3c/guard3c/"+file+".png");
        if(art==NULL())return;
        setlocalvar(key,art);
    }
    int layer=y+height;
    // The rotunda and the quay are drawn up to hole_z+9. Fit the full
    // descent between the scenery and the walkable plane, preserving order.
    int rear=openborvariant("hole_z")+14;
    if(sill+height<rear && y<bottom){
        layer=rear+trunc((y-sill)*(bottom+height-rear)*1.0/(bottom-sill));
    }
    int dx=x-trunc(openborvariant("xpos"))+openborvariant("gfx_x_offset");
    int dy=y-trunc(openborvariant("ypos"))+openborvariant("gfx_y_offset");
    int half=trunc(anchor*zoom/256.0);
    int sx=flip ? dx+half : dx-half;
    int flat=trunc(zoom*39/256.0);
    changedrawmethod(NULL(),"reset",1);
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"fillcolor",rgbcolor(18,9,24));
    changedrawmethod(NULL(),"alpha",6);
    changedrawmethod(NULL(),"scalex",zoom);
    changedrawmethod(NULL(),"scaley",flat);
    changedrawmethod(NULL(),"flipx",flip);
    changedrawmethod(NULL(),"flipy",1);
    drawsprite(art,sx,dy+trunc(feet*flat/256.0),layer-1);
    changedrawmethod(NULL(),"reset",1);
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"scalex",zoom);
    changedrawmethod(NULL(),"scaley",zoom);
    changedrawmethod(NULL(),"flipx",flip);
    // Emerge from the arch, then clear the shade on the first steps.
    if(age<135)changedrawmethod(NULL(),"alpha",6);
    int top=dy-trunc(feet*zoom/256.0);
    drawsprite(art,sx,top,layer);
    if(age<310){
        changedrawmethod(NULL(),"fillcolor",rgbcolor(38,25,48));
        changedrawmethod(NULL(),"alpha",6);
        drawsprite(art,sx,top,layer);
    }
    changedrawmethod(NULL(),"reset",1);
}

void freeTempleExitArt()
{
    int i;
    for(i=0;i<14;i++){
        void art=getlocalvar("doorArt"+i);
        if(art!=NULL()){
            setlocalvar("doorArt"+i,NULL());
            free(art);
        }
    }
    setlocalvar("doorLastDraw",NULL());
}

// Let the renderer finish its queue and allow both guards to share a cycle.
// Release these frames even when the last wave goes straight to a cutscene.
void retireTempleExitArt(int ms)
{
    void last=getlocalvar("doorLastDraw");
    if(last!=NULL() && ms>last+250)freeTempleExitArt();
}

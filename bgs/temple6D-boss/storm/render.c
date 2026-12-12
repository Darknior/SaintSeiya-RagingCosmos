int virgoStormRandom(int count)
{
    return (rand() & 2147483647)%count;
}

int virgoStormOpening(int index)
{
    if(index==0)return 43;
    if(index==1)return 119;
    if(index==2)return 305;
    if(index==3)return 366;
    if(index==4)return 834;
    if(index==5)return 894;
    if(index==6)return 1082;
    return 1158;
}

int chooseVirgoStormOpening()
{
    int first=virgoStormRandom(8);
    int camera=trunc(openborvariant("xpos")-openborvariant("gfx_x_offset"));
    int right=camera+openborvariant("hresolution");
    void previous=getlocalvar("virgo_storm_x");
    int fallback=camera+openborvariant("hresolution")/2;
    int i;
    for(i=0;i<8;i++){
        int x=virgoStormOpening((first+i)%8);
        if(x<=camera+14 || x>=right-14)continue;
        if(x!=previous)return x;
        fallback=x;
    }
    return fallback;
}

void playVirgoThunder()
{
    int volume=openborvariant("effectvol");
    if(volume<=0)return;
    void sample=getlocalvar("virgo_storm_thunder");
    if(sample==NULL()){
        sample=loadsample("data/bgs/temple6D-boss/storm/thunder.wav");
        if(sample<0)return;
        setlocalvar("virgo_storm_thunder",sample);
    }
    playsample(sample,0,volume,volume,100,0);
}

void updateVirgoRain()
{
    int volume=openborvariant("effectvol")*7/10;
    void channel=getlocalvar("virgo_rain_channel");
    if(channel!=NULL()){
        if(isactivesample(channel)){
            if(volume>0)return;
            stopchannel(channel);
        }
        setlocalvar("virgo_rain_channel",NULL());
    }
    if(volume<=0)return;

    void sample=getlocalvar("virgo_rain_sample");
    if(sample==NULL()){
        sample=loadsample("data/bgs/temple6D-boss/storm/rain-ambience.wav");
        setlocalvar("virgo_rain_sample",sample);
    }
    if(sample<0)return;

    int played=playsample(sample,1,volume,volume,100,1);
    if(played>=0)setlocalvar("virgo_rain_channel",played);
}

void drawVirgoStorm()
{
    updateVirgoRain();
    int now=openborvariant("ticks");
    void next=getlocalvar("virgo_storm_next");
    if(next==NULL()){
        setlocalvar("virgo_storm_next",now+850+virgoStormRandom(1450));
        return;
    }
    int strike=now>=next;
    if(strike){
        setlocalvar("virgo_storm_start",now);
        setlocalvar("virgo_storm_next",now+2800+virgoStormRandom(4800));
        void previousBolt=getlocalvar("virgo_storm_bolt");
        int bolt=virgoStormRandom(6);
        if(previousBolt!=NULL())bolt=(previousBolt+1+virgoStormRandom(5))%6;
        setlocalvar("virgo_storm_bolt",bolt);
        setlocalvar("virgo_storm_x",chooseVirgoStormOpening());
        setlocalvar("virgo_storm_second",virgoStormRandom(3)==0);
    }

    void start=getlocalvar("virgo_storm_start");
    if(start==NULL())return;
    int age=now-start;
    int flash=0;
    if(age<94)flash=94-age;
    else if(age>=155 && age<233 && getlocalvar("virgo_storm_second"))
        flash=(233-age)/2;
    if(flash<=0)return;

    int layer=openborvariant("PLAYER_MIN_Z")-52;
    int width=openborvariant("hresolution");
    int height=openborvariant("vresolution");
    drawbox(0,0,width,height,layer,rgbcolor(flash/3,flash/2,flash*3/4),1);
    if(flash<27)return;

    int bolt=getlocalvar("virgo_storm_bolt");
    void key="virgo_storm_sprite_"+bolt;
    void art=getlocalvar(key);
    if(art==NULL()){
        art=loadsprite("data/bgs/temple6D-boss/storm/bolt-"+bolt+".png");
        if(art==NULL())return;
        setlocalvar(key,art);
    }
    int x=trunc(getlocalvar("virgo_storm_x")-openborvariant("xpos")+openborvariant("gfx_x_offset"))-52;
    int y=trunc(-13-openborvariant("ypos")+openborvariant("gfx_y_offset"));
    setdrawmethod(NULL(),1,256,256,0,0,0,1);
    drawsprite(art,x,y,layer+1);
    changedrawmethod(NULL(),"reset",1);
    if(strike)playVirgoThunder();
}

void freeVirgoStorm()
{
    int bolt;
    for(bolt=0;bolt<6;bolt++){
        void key="virgo_storm_sprite_"+bolt;
        void art=getlocalvar(key);
        if(art!=NULL())free(art);
    }
    void sample=getlocalvar("virgo_storm_thunder");
    if(sample!=NULL())unloadsample(sample);
    void channel=getlocalvar("virgo_rain_channel");
    if(channel!=NULL())stopchannel(channel);
    sample=getlocalvar("virgo_rain_sample");
    if(sample!=NULL() && sample>=0)unloadsample(sample);
}

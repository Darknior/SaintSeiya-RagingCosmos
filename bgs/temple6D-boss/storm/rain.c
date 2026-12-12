void stopVirgoRain()
{
    void channel=getglobalvar("virgo_rain_channel");
    if(channel!=NULL()){
        if(isactivesample(channel))stopchannel(channel);
    }
    setglobalvar("virgo_rain_channel",NULL());
}

void updateVirgoRain()
{
    int volume=openborvariant("effectvol")*7/10;
    void channel=getglobalvar("virgo_rain_channel");
    if(channel!=NULL()){
        if(isactivesample(channel)){
            if(volume>0)return;
            stopVirgoRain();
        }
        setglobalvar("virgo_rain_channel",NULL());
    }
    if(volume<=0)return;

    void sample=getlocalvar("virgo_rain_sample");
    if(sample==NULL()){
        sample=loadsample("data/bgs/temple6D-boss/storm/rain-ambience.wav");
        setlocalvar("virgo_rain_sample",sample);
    }
    if(sample<0)return;

    int played=playsample(sample,1,volume,volume,100,1);
    if(played>=0)setglobalvar("virgo_rain_channel",played);
}


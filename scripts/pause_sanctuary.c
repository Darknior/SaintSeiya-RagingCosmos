#import "data/scripts/native_localization_catalog.c"
#import "data/scripts/localization.c"
#import "data/scripts/library/greek_frame.c"

void pauseSanctuaryText(int center, int y, int font, void label, int z)
{
    drawstring(center-strwidth(label,font)/2,y,font,label,z);
}

void pauseSanctuaryLabel()
{
    int lang=getglobalvar("ui_lang");
    if(lang==1 || lang==2 || lang==3)return lang==1 ? "Carte" : "Mapa";
    return "Map";
}

int pauseSanctuaryTemple()
{
    int file=openfilestream("data/levels.txt",0);
    if(file<0)return 0;

    int targetSet=openborvariant("current_set");
    int targetLevel=openborvariant("current_level");
    int set=-1;
    int entry=0;
    int position=0;
    void path="";
    // OpenBOR counts scene and character selection entries as levels too.
    while(position>=0 && set<=targetSet){
        void command=getfilestreamargument(file,0,"string");
        if(command=="set"){
            set++;
            entry=0;
        }
        else if(set==targetSet && (command=="file" || command=="scene" ||
                                  command=="select" || command=="skipselect")){
            if(entry==targetLevel && command=="file"){
                path=getfilestreamargument(file,1,"string");
                break;
            }
            entry++;
        }
        filestreamnextline(file);
        int next=getfilestreamposition(file);
        if(next==position)break;
        position=next;
    }
    closefilestream(file);

    int temple=13;
    while(temple>0){
        if(strinfirst(path,"data/levels/temple"+temple)==path)return temple;
        temple--;
    }
    return 0;
}

void pauseSanctuaryLandmark(int temple, int active, int x, int y, int z)
{
    // The door coordinates use the native 528 x 420 map sprite.
    int px=0;
    int py=0;
    int lx=0;
    int ly=0;
    void label="";
    int french=getglobalvar("ui_lang")==1;
    if(temple==1){px=426;py=353;lx=424;ly=265;label=french ? "Belier" : "Aries";}
    if(temple==2){px=286;py=320;lx=286;ly=246;label=french ? "Taureau" : "Taurus";}
    if(temple==3){px=155;py=299;lx=154;ly=311;label=french ? "Gemeaux" : "Gemini";}
    if(temple==4){px=73;py=276;lx=73;ly=212;label="Cancer";}
    if(temple==5){px=161;py=248;lx=162;ly=200;label=french ? "Lion" : "Leo";}
    if(temple==6){px=244;py=230;lx=251;ly=178;label=french ? "Vierge" : "Virgo";}
    if(temple==7){px=302;py=200;lx=304;ly=139;label=french ? "Balance" : "Libra";}
    if(temple==8){px=365;py=176;lx=366;ly=125;label=french ? "Scorpion" : "Scorpio";}
    if(temple==9){px=441;py=161;lx=477;ly=98;label=french ? "Sagittaire" : "Sagittarius";}
    if(temple==10){px=412;py=116;lx=411;ly=61;label=french ? "Capricorne" : "Capricorn";}
    if(temple==11){px=315;py=108;lx=315;ly=43;label=french ? "Verseau" : "Aquarius";}
    if(temple==12){px=236;py=98;lx=236;ly=39;label=french ? "Poissons" : "Pisces";}
    if(temple==13){px=137;py=87;lx=130;ly=17;label="Grand Pope";}
    if(temple==14){px=0;py=0;lx=45;ly=2;label="Athena";}

    pauseSanctuaryText(x+lx,y+ly+2,0,label,z+2);
    if(active){
        int frame=(openborvariant("ticks")/92)%12;
        setdrawmethod(NULL(),1,256,256,0,0,0,1);
        localizationSprite("data/bgs/sanctuary-map/gold-light"+frame+".png",
                           x+px-20,y+py-31,z+3);
        changedrawmethod(NULL(),"reset",1);
    }
}

void pauseSanctuaryMusic()
{
    int paused=openborvariant("in_level") && openborvariant("game_paused")==2;
    if(paused && !getglobalvar("pause_map_quit")){
        if(getglobalvar("pause_map_visible"))return;
        setmusicvolume(openborvariant("musicvol")/4);
        if(!getglobalvar("pause_music_reduced")){
            pausemusic(0);
            setglobalvar("pause_music_reduced",1);
        }
    }else if(getglobalvar("pause_music_reduced")){
        setmusicvolume(openborvariant("musicvol"));
        setglobalvar("pause_music_reduced",NULL());
    }
}

void pauseSanctuaryAudioStop()
{
    int sample=getglobalvar("pause_map_sample");
    int channel=getglobalvar("pause_map_channel");
    if(channel!=NULL() && channel>=0)stopchannel(channel);
    if(sample!=NULL() && sample>=0)unloadsample(sample);
    setglobalvar("pause_map_channel",NULL());
    setglobalvar("pause_map_sample",NULL());

    int clockChannel=getglobalvar("pause_map_clock_channel");
    int clockSample=getglobalvar("pause_map_clock_sample");
    if(clockChannel!=NULL() && clockChannel>=0)stopchannel(clockChannel);
    if(clockSample!=NULL() && clockSample>=0)unloadsample(clockSample);
    setglobalvar("pause_map_clock_channel",NULL());
    setglobalvar("pause_map_clock_sample",NULL());
}

void pauseSanctuaryOpen()
{
    setglobalvar("pause_map_temple",pauseSanctuaryTemple());
    setglobalvar("pause_map_visible",1);

    // Put the stage track on hold while the map plays its own music.
    pausemusic(1);
    // The sample is a PCM copy of music/prologue.ogg for the separate mixer.
    int volume=openborvariant("musicvol");
    if(volume>0){
        int sample=loadsample("data/bgs/sanctuary-map/prologue.wav");
        if(sample>=0){
            setglobalvar("pause_map_sample",sample);
            int channel=playsample(sample,0,100,100,100,1);
            if(channel>=0){
                setglobalvar("pause_map_channel",channel);
                pausesample(0,channel);
            }
        }
    }

    int clockVolume=openborvariant("effectvol")*55/100;
    if(clockVolume>0){
        int clockSample=loadsample("data/bgs/sanctuary-map/clock.wav");
        if(clockSample>=0){
            setglobalvar("pause_map_clock_sample",clockSample);
            int clockChannel=playsample(clockSample,0,clockVolume,clockVolume,100,1);
            if(clockChannel>=0){
                setglobalvar("pause_map_clock_channel",clockChannel);
                pausesample(0,clockChannel);
            }
        }
    }
}

void pauseSanctuaryStar(int x, int y, int time, int period, int offset, int z)
{
    // Use real time so the sky keeps moving while the level is paused.
    int phase=(time+offset)%period;
    if(phase>=1100)return;
    int light=phase;
    if(light>550)light=1100-light;
    int strength=light*100/550;
    int reach=2+strength*5/100;
    int rays=rgbcolor(65*strength/100,145*strength/100,255*strength/100);
    drawbox(x-reach,y,reach*2+1,1,z,rays,1);
    drawbox(x,y-reach,1,reach*2+1,z,rays,1);
    int core=reach/2;
    int rayColor=rgbcolor(95+strength,150+strength,255);
    drawbox(x-core,y,core*2+1,1,z+1,rayColor,6);
    drawbox(x,y-core,1,core*2+1,z+1,rayColor,6);
    if(strength>=60){
        drawbox(x-1,y,3,1,z+2,rgbcolor(226,246,255),0);
        drawbox(x,y-1,1,3,z+2,rgbcolor(226,246,255),0);
    }
}

void pauseSanctuarySky(int x, int y, int z)
{
    int time=openborvariant("ticks");
    pauseSanctuaryStar(x+95,y+24,time,2700,610,z);
    pauseSanctuaryStar(x+74,y+110,time,4100,2020,z);
    pauseSanctuaryStar(x+150,y+16,time,3200,2280,z);
    pauseSanctuaryStar(x+118,y+72,time,4600,3150,z);
    pauseSanctuaryStar(x+257,y+22,time,3500,1180,z);
    pauseSanctuaryStar(x+395,y+16,time,3750,330,z);
    pauseSanctuaryStar(x+468,y+22,time,4400,1550,z);
    pauseSanctuaryStar(x+681,y+28,time,3600,2900,z);
    pauseSanctuaryStar(x+723,y+62,time,3900,2660,z);
    pauseSanctuaryStar(x+774,y+28,time,3100,1250,z);
    pauseSanctuaryStar(x+823,y+87,time,2900,470,z);
    pauseSanctuaryStar(x+742,y+109,time,4650,3850,z);
    pauseSanctuaryStar(x+839,y+135,time,4200,1940,z);
    pauseSanctuaryStar(x+18,y+47,time,4300,730,z);
    pauseSanctuaryStar(x+36,y+99,time,3650,2800,z);
    pauseSanctuaryStar(x+64,y+49,time,3300,1620,z);
    pauseSanctuaryStar(x+124,y+114,time,4700,960,z);
    pauseSanctuaryStar(x+205,y+19,time,3850,1750,z);
    pauseSanctuaryStar(x+328,y+39,time,4450,720,z);
    pauseSanctuaryStar(x+775,y+90,time,4050,3380,z);
    pauseSanctuaryStar(x+828,y+48,time,3550,2140,z);
    pauseSanctuaryStar(x+300,y+45,time,3420,2680,z);
    pauseSanctuaryStar(x+371,y+56,time,3960,520,z);
    pauseSanctuaryStar(x+453,y+45,time,4520,3020,z);
}

void pauseSanctuaryClouds(int x, int y, int temple, int z)
{
    int time=openborvariant("ticks");
    int interval=78+temple*4;
    int offset=((time%(2048*interval))*3/(2*interval)+temple*97)%1024;
    int altitude=y+28+(temple%3)*7;
    void art="data/bgs/sanctuary-map/clouds/clouds-"+temple+".png";
    setdrawmethod(NULL(),1,256,256,0,0,0,1);
    localizationSprite(art,x-offset,altitude,z);
    localizationSprite(art,x-offset+1024,altitude,z);
    changedrawmethod(NULL(),"reset",1);
}

void pauseSanctuaryFrontClouds(int x, int y, int temple, int z)
{
    int time=openborvariant("ticks");
    int offset=(time/(39+temple*2)+temple*41)%1024;
    void light="day";
    if(temple>=11)light="night";
    else if(temple>=7)light="sunset";
    void art="data/bgs/sanctuary-map/clouds/front-"+light+".png";
    setdrawmethod(NULL(),1,256,256,0,0,0,1);
    localizationSprite(art,x-offset,y+114,z);
    localizationSprite(art,x-offset+1024,y+114,z);
    changedrawmethod(NULL(),"reset",1);
}

int pauseSanctuaryClockOffset(int position)
{
    // One winding around the twelve positions of the dial.
    int sign=1;
    if(position>=6)sign=-1;
    int step=position%6;
    if(step>3)step=6-step;
    if(step==0)return 0;
    if(step==1)return sign*9;
    if(step==2)return sign*16;
    return sign*18;
}

void pauseSanctuaryClock(int x, int y, int temple, int z)
{
    int lightingTemple=temple;
    if(lightingTemple<1)lightingTemple=1;
    // The base is cut to the foreground ridge in every lighting version.
    void tower="data/bgs/sanctuary-map/clock/tower-temple-"+lightingTemple+".png";
    localizationSprite(tower,x,y,z);
    localizationSprite("data/bgs/sanctuary-map/clock/zodiac-dial-temple-"+lightingTemple+".png",x+18,y+21,z+1);

    int lit=0;
    if(temple>0){
        lit=13-temple;
        if(lit<1)lit=1;
    }
    int tick=openborvariant("ticks")/190;
    int slot;
    setdrawmethod(NULL(),1,256,256,0,0,0,1);
    for(slot=12-lit;slot<12;slot++){
        int position=(slot+1)%12;
        int dx=x+42+pauseSanctuaryClockOffset(position);
        int dy=y+45-pauseSanctuaryClockOffset((position+3)%12);
        int frame=(tick+slot*2)%6;
        localizationSprite("data/bgs/sanctuary-map/clock/sector-light"+frame+".png",
                           dx-4,dy-5,z+3);
    }
    changedrawmethod(NULL(),"reset",1);
}

void pauseSanctuaryDraw(int selection, int map)
{
    int w=openborvariant("hresolution");
    int h=openborvariant("vresolution");
    int center=w/2;
    int z=1000000200;
    int navy=rgbcolor(13,19,32);
    changedrawmethod(NULL(),"reset",1);
    if(map){
        int x=center-264;
        int y=(h-420)/2;
        int mapX=center-432;
        int mapY=(h-486)/2;
        int activeTemple=getglobalvar("pause_map_temple");
        int lightingTemple=activeTemple;
        if(lightingTemple<1)lightingTemple=1;
        void art="map.png";
        if(lightingTemple<13)art="map-temple-"+lightingTemple+".png";
        localizationSprite("data/bgs/sanctuary-map/sky/"+art,mapX,mapY,z+1);
        if(lightingTemple>=12)pauseSanctuarySky(mapX,mapY,z+2);
        else if(lightingTemple==11){
            int time=openborvariant("ticks");
            pauseSanctuaryStar(mapX+95,mapY+24,time,3900,620,z+2);
            pauseSanctuaryStar(mapX+395,mapY+16,time,4300,1800,z+2);
            pauseSanctuaryStar(mapX+723,mapY+15,time,4700,2890,z+2);
        }
        pauseSanctuaryClouds(mapX,mapY,lightingTemple,z+4);
        localizationSprite("data/bgs/sanctuary-map/terrain/"+art,mapX,mapY,z+5);
        pauseSanctuaryFrontClouds(mapX,mapY,lightingTemple,z+6);
        pauseSanctuaryClock(mapX+722,mapY+259,activeTemple,z+7);

        int temple=1;
        while(temple<=14){
            pauseSanctuaryLandmark(temple,temple==activeTemple,x,y,z+8);
            temple++;
        }
        void title=pauseSanctuaryLabel();
        void back="START  /  ESC  -  "+nativeText("Back");
        int titleWidth=strwidth(title,0)+20;
        int backWidth=strwidth(back,0)+20;
        drawbox(center-titleWidth/2,4,titleWidth,20,z+7,navy,6);
        drawbox(center-backWidth/2,h-24,backWidth,20,z+7,navy,6);
        pauseSanctuaryText(center,8,0,title,z+8);
        pauseSanctuaryText(center,h-20,0,back,z+8);
        return;
    }

    int x=center-110;
    int y=h/2-36;
    int height=130;
    // Match the translucent fill used by the original pause frame.
    drawbox(x,y,220,height,z-3,navy,6);
    drawbox(x,y,220,height,z-2,navy,6);
    drawbox(x,y,220,height,z-1,navy,6);
    drawGreekFrame(x,y,220,height,z+1);
    pauseSanctuaryText(center,y+16,12,nativeText("Pause"),z+8);
    pauseSanctuaryText(center,y+43,10+(selection==0),nativeText("Continue"),z+8);
    pauseSanctuaryText(center,y+63,10+(selection==1),pauseSanctuaryLabel(),z+8);
    pauseSanctuaryText(center,y+83,10+(selection==2),nativeText("How To Play"),z+8);
    pauseSanctuaryText(center,y+103,10+(selection==3),nativeText("End Game"),z+8);
}

void pauseSanctuaryNativeKeys(int keys)
{
    int p=0;
    while(p<4){
        changeplayerproperty(p,"newkeys",keys);
        p++;
    }
}

void pauseSanctuaryMenuSound(int confirm)
{
    int sample=openborvariant("global_sample_beep");
    if(confirm)sample=openborvariant("global_sample_beep_2");
    int volume=openborvariant("effectvol");
    if(sample<0 || volume<=0)return;

    int channel=playsample(sample,0,volume,volume,100,0);
    if(channel>=0)pausesample(0,channel);
}

int pauseSanctuaryMenu()
{
    if(!openborvariant("in_level") || openborvariant("game_paused")!=2){
        if(getglobalvar("pause_map_selection")!=NULL()){
            pauseSanctuaryAudioStop();
            setglobalvar("pause_map_visible",NULL());
            setglobalvar("pause_map_selection",NULL());
            setglobalvar("pause_map_quit",NULL());
        }
        return 0;
    }

    if(getglobalvar("pause_map_quit")){
        // Native Quit uses its own selection and resets party state.
        pauseSanctuaryNativeKeys(1024);
        return 1;
    }

    int selection=getglobalvar("pause_map_selection");
    int armed=selection!=NULL();
    if(!armed)selection=0;
    int map=getglobalvar("pause_map_visible");
    int testMode=openborvariant("current_set")==1;
    int attackConfirms=!testMode || (!map && selection==2);
    int p=0;
    int direction=0;
    int confirm=0;
    int back=0;
    while(p<4){
        int keys=getplayerproperty(p,"newkeys");
        if(armed && getplayerproperty(p,"entity")!=NULL()){
            if(keys&1)direction=-1;
            if(keys&2)direction=1;
            if((keys&1024) || (attackConfirms && (keys&16)))confirm=1;
            if((keys&4096) || (map && (keys&256)))back=1;
        }
        // In Story Mode, leave the existing attack shortcut for level testing.
        int mask=1024+4096+3;
        if(attackConfirms)mask=mask+16;
        if(map)mask=8191;
        changeplayerproperty(p,"newkeys",keys & (8191-mask));
        p++;
    }

    if(map){
        if(confirm || back){
            pauseSanctuaryAudioStop();
            pauseSanctuaryMenuSound(1);
            setglobalvar("pause_map_visible",0);
            pausemusic(0);
            pauseSanctuaryDraw(selection,0);
        }
        else pauseSanctuaryDraw(selection,1);
        return 1;
    }

    selection=(selection+direction+4)%4;
    setglobalvar("pause_map_selection",selection);
    if(back || (confirm && selection==0)){
        pauseSanctuaryNativeKeys(4096);
        return 1;
    }
    if(confirm && selection==2){
        pauseSanctuaryMenuSound(1);
        pauseSanctuaryNativeKeys(0);
        setglobalvar("pause_guide_requested",1);
        return 1;
    }
    if(confirm && selection==3){
        setglobalvar("pause_map_quit",1);
        pauseSanctuaryNativeKeys(2);
        return 1;
    }
    if(confirm && selection==1){
        pauseSanctuaryMenuSound(1);
        pauseSanctuaryOpen();
        pauseSanctuaryDraw(selection,1);
        return 1;
    }

    if(direction)pauseSanctuaryMenuSound(0);
    pauseSanctuaryDraw(selection,0);
    return 0;
}


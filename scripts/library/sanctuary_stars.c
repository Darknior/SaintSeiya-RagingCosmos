#ifndef SANCTUARY_STARS
#define SANCTUARY_STARS 1

void drawSanctuaryStar(int x, int y, int time, int period, int offset, int z)
{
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

#endif

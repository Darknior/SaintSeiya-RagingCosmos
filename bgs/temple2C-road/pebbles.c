#import "data/bgs/temple2C-road/fauna/render.c"
#import "data/bgs/temple2C-road/grass.c"
#import "data/bgs/temple2C-road/bounds.c"
#import "data/scripts/library/ground_pebbles.c"

void main()
{
    if(openborvariant("game_paused"))return;
    int now=openborvariant("elapsed_time");
    int shake=openborvariant("gfx_y_offset");
    void last=getlocalvar("stone_offset");
    void start=getlocalvar("stone_impact");
    float age=1.0;
    if(start!=NULL())age=(now-start)*1.0/openborvariant("game_speed");
    if(last!=NULL() && age>=0.42 && (shake-last>=2 || last-shake>=2)){
        setlocalvar("stone_impact",now);
        age=0.0;
    }
    setlocalvar("stone_offset",shake);

    int cx=trunc(openborvariant("xpos"))-openborvariant("gfx_x_offset");
    int cy=trunc(openborvariant("ypos"))-shake;
    int layer=openborvariant("hole_z")+1;
    int shadow=rgbcolor(79,45,59);
    changedrawmethod(NULL(),"reset",1);
    drawAscentGrass(cx,cy,now,layer);
    drawPlateauFauna(now,cx,cy);
    // Stable world-space slots. Only sample the visible part of the climb.
    int i;
    for(i=trunc(cy/14);i<=trunc((cy+510)/14);i++){
        int depth=i*14+(i*37+i*i*7)%13;
        if(depth<495 || depth>7905)continue;
        int left=trunc(ascentBound(0,depth))+12;
        int right=trunc(ascentBound(2000,depth))-12;
        int x=left+(i*173+i*i*31+29)%(right-left)-cx;
        if(x< -12 || x>876)continue;
        int y=depth-cy;
        int shape=(i*5+trunc(i/7))%8;
        void stone=getlocalvar("ground_pebble_"+shape);
        if(stone==NULL()){
            stone=loadsprite("data/bgs/temple0/ground-pebbles/pebble-"+shape+".png");
            if(stone==NULL())continue;
            setlocalvar("ground_pebble_"+shape,stone);
        }
        float t=(age-(i%6)*0.013)/(0.22+0.025*(i%5));
        int lift=0;
        if(t>0 && t<1)lift=trunc(4.0*t*(1.0-t)*(3+i%4)+0.5);
        // Vary scale independently of the shape, anchored at ground contact.
        int size=(i*3+trunc(i/11))%5;
        int scale=288+size*40;
        int half=trunc((2+trunc(shape/4))*scale/256.0+0.5);
        drawbox(x-half,y+1,2*half+1,1,layer,shadow,6);
        changedrawmethod(NULL(),"enabled",1);
        changedrawmethod(NULL(),"scalex",scale);
        changedrawmethod(NULL(),"scaley",scale);
        drawsprite(stone,x-trunc(5*scale/256.0),y-trunc(7*scale/256.0)-lift,layer+1);
        changedrawmethod(NULL(),"reset",1);
    }
}

void ondestroy()
{
    freePlateauFauna();
    freeAscentGrass();
    freeGroundPebbles();
}


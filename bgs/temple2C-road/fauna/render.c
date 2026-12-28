// Coordinates are relative to the landing centre. Keep the routes inside the props.
void plateauAnimal(int kind, int x, int z, int span, float t, int cx, int cy)
{
    if(z-cy < -28 || z-cy > 540)return;
    float period=5.8;
    if(kind==1)period=4.3;
    if(kind==2)period=7.6;
    float pass=t/period;
    int flip=trunc(pass)%2;
    float u=pass-trunc(pass);
    float travel=u;
    int frame=0;
    int rise=0;
    int half=28;
    int foot=16;
    void folder="data/bgs/temple2C-road/fauna/snake-";
    if(kind==0){
        folder="data/bgs/temple2A-road/fauna/frog-";
        half=11;
        foot=17;
        float hop=u*4;
        float jump=(hop-trunc(hop))*3.4;
        if(jump>1)jump=1;
        travel=(trunc(hop)+jump)/4.0;
        rise=trunc(61*jump*(1-jump));
        frame=trunc(jump*6)%6;
    }else if(kind==1){
        folder="data/bgs/temple2C-road/fauna/lizard-";
        float run=u*3;
        float dash=(run-trunc(run))*2.35;
        if(dash>1)dash=1;
        travel=(trunc(run)+dash*dash*(3-2*dash))/3.0;
        frame=trunc(dash*36)%12;
    }else{
        frame=trunc(t*13)%12;
    }
    if(flip)travel=1-travel;
    x+=trunc(span*travel);
    z+=trunc(14*sin(travel*6.283+kind));
    if(x-cx < -32 || x-cx>896)return;
    void key="plateau_fauna_"+kind+"_"+frame;
    void sprite=getlocalvar(key);
    if(sprite==NULL()){
        sprite=loadsprite(folder+frame+".png");
        if(sprite==NULL())return;
        setlocalvar(key,sprite);
    }
    int depth=z;
    if(getglobalvar("special_covers_scenery"))depth=openborvariant("hole_z");
    int width=half-4;
    if(kind==0)width-=trunc(rise/5);
    drawbox(x-cx-width,z-cy,2*width,2,depth,rgbcolor(62,38,61),6);
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"flipx",flip);
    drawsprite(sprite,x-cx-half,z-cy-foot-rise,depth);
    changedrawmethod(NULL(),"reset",1);
}

void drawPlateauFauna(int now,int cx,int cy)
{
    float t=now*1.0/openborvariant("game_speed");
    plateauAnimal(1,1405,7710,268,t+1.6,cx,cy);
    plateauAnimal(0,304,7119,204,t+3.1,cx,cy);
    plateauAnimal(2,1380,6270,321,t+6.9,cx,cy);
    plateauAnimal(1,314,5672,262,t+4.4,cx,cy);
    plateauAnimal(0,1470,4774,213,t+8.7,cx,cy);
    plateauAnimal(2,310,4180,265,t+2.7,cx,cy);
    plateauAnimal(1,1410,3330,245,t+7.3,cx,cy);
    plateauAnimal(0,332,2690,183,t+5.4,cx,cy);
    plateauAnimal(1,358,2553,232,t+1.0,cx,cy);
    plateauAnimal(2,1420,1946,314,t+4.5,cx,cy);
    plateauAnimal(0,286,1098,199,t+9.3,cx,cy);
}

void freePlateauFauna()
{
    int kind;
    int frame;
    for(kind=0;kind<3;kind++){
        for(frame=0;frame<12;frame++){
            void key="plateau_fauna_"+kind+"_"+frame;
            void sprite=getlocalvar(key);
            if(sprite!=NULL()){
                free(sprite);
                setlocalvar(key,NULL());
            }
        }
    }
}

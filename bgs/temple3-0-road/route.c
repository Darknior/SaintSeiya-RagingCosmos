// Flight centres match the six 2280 px panels. Flat areas join at the seams.
float gemFloor(float x)
{
    if(x<0)x=0;
    if(x>13679)x=13679;
    int panel=trunc(x/2280.0);
    float run=x-panel*2280-485;
    if(run<0)run=0;
    if(run>1030)run=1030;
    return 2796-panel*405-run*405.0/1030;
}

// Keep the real enemy out of reach while the approach sprite is visible.
int gemEntrance(void guard, float x, float z)
{
    if(getentityvar(guard,"entryDone"))return 0;
    void start=getentityvar(guard,"leapStart");
    int scene=getentityvar(guard,"entryScene");
    int gold=getentityvar(guard,"goldGuard");
    int now=trunc(openborvariant("elapsed_time")*1000.0/openborvariant("game_speed"));
    if(start==NULL() && !scene){
        if(getentityproperty(guard,"a")<800){
            setentityvar(guard,"entryDone",1);
            return 0;
        }
        float altitude=getentityproperty(guard,"a");
        scene=1;
        if(altitude>1100)scene=2;
        if(altitude>1400)scene=3;
        gold=getentityproperty(guard,"defaultname")=="SOLDIER1";
        setentityvar(guard,"entryScene",scene);
        setentityvar(guard,"goldGuard",gold);
        if(scene==2)x=gold ? 4550 : 4370;
        if(scene==3)x=gold ? 9100 : 8885;
        setentityvar(guard,"entryX",x);
        setentityvar(guard,"entryZ",z);
        setentityvar(guard,"leapArt",getentityproperty(guard,"defaultname")=="staff3c" ? 4 : 1);
        changeentityproperty(guard,"noaicontrol",1);
    }
    if(start==NULL()){
        float lead=0;
        int slot;
        for(slot=0;slot<openborvariant("maxplayers");slot++){
            void hero=getplayerproperty(slot,"entity");
            if(hero!=NULL() && !getentityproperty(hero,"dead") && getentityproperty(hero,"x")>lead)lead=getentityproperty(hero,"x");
        }
        // Wait for the scrolling stop on this landing, even if a player pauses mid-flight.
        int stop=1710+2280*trunc((x-1515)/2280.0);
        int delta=trunc(openborvariant("xpos"))-stop;
        int ready=0;
        if(scene==1 && delta>=-3 && delta<=3){
            if(getentityvar(guard,"stillSince")==NULL())setentityvar(guard,"stillSince",now);
            if(now-getentityvar(guard,"stillSince")>=200)ready=1;
        }else if(scene==1)setentityvar(guard,"stillSince",NULL());
        if(ready || (scene==2 && (lead>=4250 || openborvariant("xpos")>=3870)) ||
           (scene==3 && (lead>=8720 || openborvariant("xpos")>=8310))){
            start=now;
            if(scene==2 && gold)start+=270;
            if(scene==3){
                if(gold)start+=460;
            }
            setentityvar(guard,"leapStart",start);
        }
    }
    // Aim once on takeoff. The player can still dodge during the jump.
    if(scene==3 && start!=NULL() && now-start>=1030 && !getentityvar(guard,"aimed")){
        float aim=openborvariant("xpos")+432;
        float best=20000;
        int k;
        for(k=0;k<openborvariant("maxplayers");k++){
            void player=getplayerproperty(k,"entity");
            if(player==NULL() || getentityproperty(player,"dead"))continue;
            float dx=getentityproperty(player,"x")-x;
            if(dx<0)dx=-dx;
            if(dx<best){
                best=dx;
                aim=getentityproperty(player,"x");
            }
        }
        float goal;
        if(aim<8700)aim=8700;
        if(aim>9250)aim=9250;
        goal=aim+(gold ? 70 : -70);
        setentityvar(guard,"entryX",goal);
        setentityvar(guard,"faceRight",goal<aim);
        setentityvar(guard,"aimed",1);
    }
    int duration=1550;
    if(scene==2)duration=440;
    if(scene==3)duration=1780;
    if(start==NULL() || now-start<duration){
        if(getentityproperty(guard,"animationID")!=openborconstant("ANI_FOLLOW2")){
            changeentityproperty(guard,"animation",openborconstant("ANI_FOLLOW2"));
        }
        changeentityproperty(guard,"velocity",0,0,0);
        changeentityproperty(guard,"position",getentityvar(guard,"entryX"),getentityvar(guard,"entryZ"),950);
        return 1;
    }
    if(!getentityvar(guard,"landed")){
        changeentityproperty(guard,"position",getentityvar(guard,"entryX"),getentityvar(guard,"entryZ"),0);
        changeentityproperty(guard,"velocity",0,0,0);
        changeentityproperty(guard,"direction",scene==3 ? getentityvar(guard,"faceRight") : x<openborvariant("xpos")+432);
        changeentityproperty(guard,"takeaction",NULL());
        changeentityproperty(guard,"aiflag","jumping",0);
        changeentityproperty(guard,"aiflag","drop",0);
        changeentityproperty(guard,"aiflag","attacking",0);
        changeentityproperty(guard,"animation",openborconstant("ANI_IDLE"));
        changeentityproperty(guard,"aiflag","idling",1);
        setentityvar(guard,"landed",1);
    }
    if(now-start<duration+150)return 1;
    changeentityproperty(guard,"noaicontrol",0);
    setentityvar(guard,"entryDone",1);
    return 0;
}

void main()
{
    if(openborvariant("game_paused"))return;
    float camera=gemFloor(openborvariant("xpos")+432)-320;
    if(camera<451)camera=(camera-46)*451.0/405;
    // OpenBOR reserves 12 pixels below a horizontal stage for impact shake.
    if(camera>2388)camera=2388;
    if(camera<0)camera=0;
    // Keep the native follow pass on the same row between script updates.
    camera=trunc(camera);
    changeopenborvariant("scrollminz",camera);
    changeopenborvariant("scrollmaxz",camera);
    changeopenborvariant("ypos",camera);

    int i;
    for(i=0;i<openborvariant("ent_max");i++){
        void actor=getentity(i);
        if(typeof(actor)!=openborconstant("VT_PTR") || actor==NULL())continue;
        int kind=getentityproperty(actor,"type");
        if(kind==openborconstant("TYPE_PANEL")){
            void name=getentityproperty(actor,"defaultname");
            if(name=="horloge-segment" || name=="horloge-flame"){
                int flame=name=="horloge-flame";
                changeentityproperty(actor,"position",openborvariant("xpos")+(flame ? 430 : 411),trunc(camera)+(flame ? 44 : 89),0);
            }
            continue;
        }
        if(kind!=openborconstant("TYPE_PLAYER") && kind!=openborconstant("TYPE_ENEMY") && kind!=openborconstant("TYPE_ITEM"))continue;
        float x=getentityproperty(actor,"x");
        float z=getentityproperty(actor,"z");
        if(kind==openborconstant("TYPE_ENEMY") && gemEntrance(actor,x,z))continue;
        // Collected items are parked offstage by OpenBOR until removal.
        if(kind==openborconstant("TYPE_ITEM") && z>=100000)continue;
        float ground=gemFloor(x);
        void last=getentityvar(actor,"gemLastX");
        if(last==NULL() && kind==openborconstant("TYPE_PLAYER"))z=ground+getentityproperty(actor,"playerindex")*18-12;
        if(last!=NULL() && kind==openborconstant("TYPE_PLAYER"))z+=ground-gemFloor(last);
        setentityvar(actor,"gemLastX",x);
        float radius=65;
        float distance=x-trunc(x/2280.0)*2280-1000;
        if(distance<0)distance=-distance;
        if(distance<515)radius=46+distance*0.035;
        if(x>12860)radius=35;
        if(z<ground-radius)z=ground-radius;
        if(z>ground+radius)z=ground+radius;
        if(kind==openborconstant("TYPE_PLAYER")){
            if(z<camera+140)z=camera+140;
            if(z>camera+462)z=camera+462;
        }
        changeentityproperty(actor,"z",z);
    }
}

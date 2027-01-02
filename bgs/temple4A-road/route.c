#import "data/scripts/library/temple_exit.c"

// The leaping and climbing guards stay out of reach until the kneeling pose ends.
void cancerEntrance(void actor,int ms)
{
    if(getentityvar(actor,"entryDone") || getentityproperty(actor,"dead"))return;
    void start=getentityvar(actor,"leapStart");
    if(start==NULL()){
        void model=getentityproperty(actor,"defaultname");
        if(getentityproperty(actor,"a")<800 || (model!="guard3c" && model!="staff3c")){
            setentityvar(actor,"entryDone",1);
            return;
        }
        // Each guard is spawned at a camera stop. Keep the landing in world space.
        start=ms;
        // Read the entry marker before parking the combat entity at 950.
        setentityvar(actor,"bridgeClimb",model=="guard3c" && getentityproperty(actor,"a")>1100);
        setentityvar(actor,"leapStart",start);
        setentityvar(actor,"entryX",getentityproperty(actor,"x"));
        setentityvar(actor,"entryZ",getentityproperty(actor,"z"));
        changeentityproperty(actor,"noaicontrol",1);
    }
    int age=ms-start;
    float x=getentityvar(actor,"entryX");
    float z=getentityvar(actor,"entryZ");
    int climbing=getentityvar(actor,"bridgeClimb");
    int stand=climbing ? 1720 : 1390;
    if(age<stand){
        if(getentityproperty(actor,"animationID")!=openborconstant("ANI_FOLLOW2"))
            changeentityproperty(actor,"animation",openborconstant("ANI_FOLLOW2"));
        changeentityproperty(actor,"velocity",0,0,0);
        changeentityproperty(actor,"position",x,z,950);
        return;
    }
    if(!getentityvar(actor,"landed")){
        changeentityproperty(actor,"position",x,z,0);
        changeentityproperty(actor,"velocity",0,0,0);
        changeentityproperty(actor,"direction",x<openborvariant("xpos")+432);
        changeentityproperty(actor,"takeaction",NULL());
        changeentityproperty(actor,"aiflag","jumping",0);
        changeentityproperty(actor,"aiflag","drop",0);
        changeentityproperty(actor,"aiflag","attacking",0);
        changeentityproperty(actor,"animation",openborconstant("ANI_IDLE"));
        changeentityproperty(actor,"aiflag","idling",1);
        setentityvar(actor,"landed",1);
    }
    if(age>=stand+(climbing ? 240 : 160)){
        changeentityproperty(actor,"noaicontrol",0);
        setentityvar(actor,"entryDone",1);
    }
}

void main()
{
    // Let the engine handle pits, lives and respawn. Only hide actors
    // behind the bridge masonry once they have actually fallen below it.
    int ms=trunc(openborvariant("elapsed_time")*1000.0/openborvariant("game_speed"));
    int paused=openborvariant("game_paused");
    int i;
    for(i=0;i<openborvariant("ent_max");i++){
        void actor=getentity(i);
        if(actor==NULL() || !getentityproperty(actor,"exists"))continue;
        int kind=getentityproperty(actor,"type");
        if(kind!=openborconstant("TYPE_PLAYER") && kind!=openborconstant("TYPE_ENEMY") &&
           kind!=openborconstant("TYPE_ITEM"))continue;
        if(!paused && kind==openborconstant("TYPE_ENEMY")){
            if(updateTempleExit(actor,ms,4,1))continue;
            cancerEntrance(actor,ms);
        }
        if(getentityproperty(actor,"a") < -20){
            if(!getentityvar(actor,"cancerPitLayer")){
                setentityvar(actor,"cancerPitPreviousLayer",getentityproperty(actor,"setlayer"));
                setentityvar(actor,"cancerPitLayer",1);
            }
            changeentityproperty(actor,"setlayer",-10);
            changeentityproperty(actor,"sortid",-10);
        }else if(getentityvar(actor,"cancerPitLayer")){
            changeentityproperty(actor,"setlayer",getentityvar(actor,"cancerPitPreviousLayer"));
            changeentityproperty(actor,"sortid",0);
            setentityvar(actor,"cancerPitLayer",NULL());
        }
    }
}

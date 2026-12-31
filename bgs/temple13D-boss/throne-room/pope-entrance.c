#import "data/scripts/library/cinematic_gfx_actor.c"

void findPopeEntranceActor()
{
    void pope=getlocalvar("pope_entrance_actor");
    if(pope!=NULL())return pope;
    int i;
    for(i=0;i<openborvariant("ent_max");i++){
        void entity=getentity(i);
        if(entity==NULL())continue;
        if(!getentityproperty(entity,"exists"))continue;
        if(getentityproperty(entity,"defaultname")=="great_pope"){
            setlocalvar("pope_entrance_actor",entity);
            setglobalvar("pope_intro_walk",NULL());
            return entity;
        }
    }
    return NULL();
}

void finishPopeEntrance(void pope)
{
    hideCinematicGfxActor("pope_entrance_pose_actor");
    changeentityproperty(pope,"position",670,390,0);
    changeentityproperty(pope,"direction",0);
    changeentityproperty(pope,"animation",openborconstant("ANI_IDLE"),1);
    changedrawmethod(pope,"reset",1);
    setlocalvar("pope_entrance_done",1);
}

void drawPopeEntranceActor()
{
    if(getlocalvar("pope_entrance_done"))return;
    void pope=findPopeEntranceActor();
    if(pope==NULL())return;

    int now=trunc(openborvariant("elapsed_time")*1000.0/openborvariant("game_speed"));
    void walkStart=getlocalvar("pope_entrance_walk_start");
    if(walkStart==NULL() && getglobalvar("pope_intro_walk")==1){
        walkStart=now;
        setlocalvar("pope_entrance_walk_start",walkStart);
        setglobalvar("pope_intro_walk",NULL());
    }
    int age=0;
    if(walkStart!=NULL())age=now-walkStart;
    if(age>=1150 || getentityvar(pope,"skip_entrance")==1){
        finishPopeEntrance(pope);
        return;
    }

    // The native actor still runs the original spawn dialogue. Reveal him
    // only after the stage figure reaches the native combat coordinates.
    changedrawmethod(pope,"enabled",1);
    changedrawmethod(pope,"scalex",0);

    int x=600;
    int foot=303;
    int pose=0;
    int scale=256;
    if(walkStart!=NULL()){
        pose=1;
        scale=154;
        if(age>=175){
            int travel=age-175;
            x+=travel*70/975;
            foot+=travel*87/975;
            scale+=travel*102/975;
            int step=(travel/118)%4;
            pose=2+step;
            if(step==3)pose=3;
        }
    }

    showCinematicGfxActor("pope_entrance_pose_actor","pope_entrance_pose",
                          pose,x,foot,0,scale);
}

void freePopeEntranceActor()
{
    hideCinematicGfxActor("pope_entrance_pose_actor");
    setglobalvar("pope_intro_walk",NULL());
}


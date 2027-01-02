#import "data/scripts/library/temple_exit.c"
#import "data/bgs/temple2A-road/seiya-test-offense.c"

#import "data/bgs/temple2C-road/bounds.c"
#import "data/bgs/temple2C-road/kiki-bonus.c"

// Follow a sloping boundary only while trying to walk through it.
float followAscent(void actor, int kind, float x, float z, float scroll)
{
    if(openborvariant("textbox") || getentityproperty(actor,"dead") ||
       getentityproperty(actor,"a")>0 || getentityproperty(actor,"attacking"))return z;
    int anim=getentityproperty(actor,"animationid");
    if(anim!=openborconstant("ANI_IDLE") && anim!=openborconstant("ANI_WALK") &&
       anim!=openborconstant("ANI_RUN") && anim!=openborconstant("ANI_BACKWALK"))return z;
    int now=openborvariant("elapsed_time");
    if(getentityvar(actor,"ascent_slide_tick")==now)return z;
    int side=0;
    if(kind==openborconstant("TYPE_PLAYER")){
        int slot=getentityproperty(actor,"playerindex");
        if(playerkeys(slot,0,"movedown"))return z;
        if(playerkeys(slot,0,"moveleft"))side--;
        if(playerkeys(slot,0,"moveright"))side++;
    }else{
        float speed=getentityproperty(actor,"xdir");
        if(speed>0)side=1;
        if(speed<0)side=-1;
        if(!side){
            void target=findtarget(actor);
            if(typeof(target)!=openborconstant("VT_PTR") || target==NULL())return z;
            float dx=getentityproperty(target,"x")-x;
            if(dx>55)side=1;
            if(dx< -55)side=-1;
        }
    }
    if(!side)return z;
    float probe=x+side*2;
    float edge=ascentBound(probe,z);
    if((probe-edge)*side<=0)return z;
    float step=1.5;
    float best=z;
    float gain=0;
    int dir;
    for(dir=-1;dir<=1;dir+=2){
        float test=z+dir*step;
        if(test<390 || test>5693 || test<scroll+164 || test>scroll+442)continue;
        float delta=(ascentBound(probe,test)-edge)*side;
        if(delta>gain){
            gain=delta;
            best=test;
        }
    }
    if(kind==openborconstant("TYPE_PLAYER") && best>z && playerkeys(getentityproperty(actor,"playerindex"),0,"moveup"))return z;
    if(best!=z)setentityvar(actor,"ascent_slide_tick",now);
    return best;
}

void main()
{
    if(openborvariant("game_paused"))return;
    if(!getlocalvar("initial_camera")){
        changeopenborvariant("xpos",0);
        setlocalvar("initial_camera",1);
    }
    // Only settle at actual 2C wave stops, never on a staircase.
    int cameraX=trunc(openborvariant("xpos"));
    int cameraY=trunc(openborvariant("ypos"));
    int tick=openborvariant("elapsed_time");
    int rise=5297-cameraY;
    int landing=trunc((rise+367)/735.0);
    int stop=735*landing;
    int settled=0;
    if(getlocalvar("landingTick")==NULL() || cameraX!=getlocalvar("landingCamX") || cameraY!=getlocalvar("landingCamY")){
        setlocalvar("landingTick",tick);
        setlocalvar("landingCamX",cameraX);
        setlocalvar("landingCamY",cameraY);
    }
    if(rise>=stop-8 && rise<=stop+8 && tick-getlocalvar("landingTick")>=openborvariant("game_speed")/5)settled=1;
    setSeiyaRoadOffense(10);
    int i;
    for(i=0; i<openborvariant("ent_max"); i++){
        void actor=getentity(i);
        if(typeof(actor)!=openborconstant("VT_PTR") || actor==NULL())continue;
        int kind=getentityproperty(actor,"type");
        if(kind!=openborconstant("TYPE_PLAYER") && kind!=openborconstant("TYPE_ENEMY"))continue;
        float z=getentityproperty(actor,"z");
        float x=getentityproperty(actor,"x");
        if(kind==openborconstant("TYPE_PLAYER") && !getentityvar(actor,"ascent_spawn")){
            setentityvar(actor,"ascent_spawn",1);
            if(openborvariant("ypos")>5283){
                changeopenborvariant("xpos",0);
                x=220+getentityproperty(actor,"playerindex")*45;
                changeentityproperty(actor,"direction",1);
            }else{
                x=openborvariant("xpos")+432;
            }
        }
        float scroll=openborvariant("ypos");
        // Kiki has a dedicated patrol; do not let the generic enemy bounds or AI pin him in a corner.
        if(kind==openborconstant("TYPE_ENEMY") && getentityproperty(actor,"defaultname")=="kiki_bonus"){
            updateKikiBonus(actor,tick,scroll);
            continue;
        }
        // Keep incoming guards on their own landing until the camera reaches it.
        if(kind==openborconstant("TYPE_ENEMY")){
            if(updateTempleExit(actor,trunc(tick*1000.0/openborvariant("game_speed")),2,settled && landing==7))continue;
            if(!getentityvar(actor,"landing_ready")){
                if(getentityvar(actor,"landing_z")==NULL()){
                    if(z<390)z=390;
                    setentityvar(actor,"landing_z",z);
                    setentityvar(actor,"landing_x",ascentBound(x,z));
                    void model=getentityproperty(actor,"defaultname");
                    if(model=="guard3c" || model=="staff3c"){
                        setentityvar(actor,"leapArt",model=="staff3c" ? 4 : 1);
                        changeentityproperty(actor,"noaicontrol",1);
                    }
                    if(z<scroll+164)changeentityproperty(actor,"noaicontrol",1);
                }
                z=getentityvar(actor,"landing_z");
                x=getentityvar(actor,"landing_x");
                if(getentityvar(actor,"leapArt")){
                    int ms=trunc(openborvariant("elapsed_time")*1000.0/openborvariant("game_speed"));
                    void start=getentityvar(actor,"leapStart");
                    if(start==NULL() && settled && z>=scroll+164 && z<=scroll+450){
                        start=ms;
                        if((landing==3 || landing==4 || (landing==7 && x>1750)) && getentityvar(actor,"leapArt")==4)start+=400;
                        setentityvar(actor,"leapStart",start);
                    }
                    if(z<scroll+164 && start!=NULL())z=scroll+164;
                    if(z>scroll+442)z=scroll+442;
                    if(z>5693)z=5693;
                    x=ascentBound(x,z);
                    if(start==NULL() || ms-start<1550){
                        // Height alone leaves a gfxshadow on the landing.
                        if(getentityproperty(actor,"animationID")!=openborconstant("ANI_FOLLOW2")){
                            changeentityproperty(actor,"animation",openborconstant("ANI_FOLLOW2"));
                        }
                        changeentityproperty(actor,"velocity",0,0,0);
                        changeentityproperty(actor,"position",x,z,950);
                        continue;
                    }
                    if(!getentityvar(actor,"leapDone")){
                        changeentityproperty(actor,"position",x,z,0);
                        changeentityproperty(actor,"velocity",0,0,0);
                        changeentityproperty(actor,"direction",x<openborvariant("xpos")+432);
                        changeentityproperty(actor,"takeaction",NULL());
                        changeentityproperty(actor,"aiflag","jumping",0);
                        changeentityproperty(actor,"aiflag","drop",0);
                        changeentityproperty(actor,"aiflag","attacking",0);
                        changeentityproperty(actor,"animation",openborconstant("ANI_IDLE"));
                        changeentityproperty(actor,"aiflag","idling",1);
                        setentityvar(actor,"leapDone",1);
                    }
                    if(ms-start<1750)continue;
                    x=getentityproperty(actor,"x");
                    z=getentityproperty(actor,"z");
                }else if(z<scroll+164){
                    changeentityproperty(actor,"x",x);
                    changeentityproperty(actor,"z",z);
                    continue;
                }
                changeentityproperty(actor,"noaicontrol",0);
                setentityvar(actor,"landing_ready",1);
            }
        }
        if(z<scroll+164)z=scroll+164;
        if(z>scroll+442)z=scroll+442;
        if(z>5693)z=5693;
        if(z<390)z=390;
        // Keep the party in view during a turn, including multiplayer.
        if(kind==openborconstant("TYPE_PLAYER")){
            float left=openborvariant("xpos")+22;
            if(x<left)x=left;
            if(x>left+820)x=left+820;
        }
        z=followAscent(actor,kind,x,z,scroll);
        x=ascentBound(x,z);
        changeentityproperty(actor,"x",x);
        changeentityproperty(actor,"z",z);
    }
}

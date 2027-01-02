#import "data/bgs/temple2C-road/bounds.c"

// Kiki has a private movement controller: the regular flee AI can become
// trapped against the sloping collision strips in the Taurus ascent.
float kikiAbs(float value)
{
    if(value<0)return -value;
    return value;
}

float kikiPatrolX(float fraction, float z, float screenLeft, float screenRight)
{
    float west=ascentBound(screenLeft+24,z)+24;
    float east=ascentBound(screenRight-24,z)-24;
    if(west<screenLeft+30)west=screenLeft+30;
    if(east>screenRight-30)east=screenRight-30;
    if(east<west)return ascentBound((screenLeft+screenRight)/2,z);
    return west+(east-west)*fraction;
}

void kikiSetAnimation(void actor, int animation)
{
    if(getentityproperty(actor,"animationid")!=animation){
        changeentityproperty(actor,"takeaction",NULL());
        changeentityproperty(actor,"aiflag","attacking",0);
        changeentityproperty(actor,"aiflag","idling",1);
        changeentityproperty(actor,"animation",animation);
    }
}

void kikiReleaseLanding(void actor)
{
    // Remove the enemy classification first, then expire the invisible actor.
    // The Kiki-only wait is also explicitly cleared if no other enemy is alive.
    changeentityproperty(actor,"type",openborconstant("TYPE_NONE"));
    changeentityproperty(actor,"lifespancountdown",-1);
    int i;
    for(i=0;i<openborvariant("ent_max");i++){
        void other=getentity(i);
        if(other==NULL() || other==actor || !getentityproperty(other,"exists"))continue;
        if(getentityproperty(other,"type")==openborconstant("TYPE_ENEMY") && !getentityproperty(other,"dead"))return;
    }
    changeopenborvariant("waiting",0);
}

void updateKikiBonus(void actor, int tick, float scroll)
{
    int speed=openborvariant("game_speed");
    if(speed<=0)return;
    float left=openborvariant("xpos");
    float right=left+openborvariant("hresolution");
    float x=getentityproperty(actor,"x");
    float z=getentityproperty(actor,"z");
    changeentityproperty(actor,"noaicontrol",1);
    changeentityproperty(actor,"velocity",0,0,0);

    void started=getentityvar(actor,"kiki_bonus_start");
    if(started==NULL()){
        // Activation depends on visibility / the native wave wait, never on an
        // exact camera coordinate or an exact landing index.
        if(!openborvariant("waiting") && (z<scroll+164 || z>scroll+442)){
            changeentityproperty(actor,"invincible",1);
            return;
        }
        started=tick;
        setentityvar(actor,"kiki_bonus_start",tick);
        setentityvar(actor,"kiki_bonus_hits",0);
        setentityvar(actor,"kiki_patrol_step",0);
        setentityvar(actor,"kiki_patrol_since",tick);
        setentityvar(actor,"kiki_patrol_tick",tick);
        changeentityproperty(actor,"invincible",0);
        z=scroll+290;
        x=kikiPatrolX(0.50,z,left,right);
        changeentityproperty(actor,"position",x,z,0);
    }

    void escaping=getentityvar(actor,"kiki_bonus_exit");
    if(escaping==NULL() && (getentityvar(actor,"kiki_bonus_hits")>=4 || tick-started>=15*speed)){
        int facingRight=x>(left+right)/2;
        float endRun=facingRight ? right-85 : left+85;
        endRun=ascentBound(endRun,z);
        if(facingRight && endRun<x)endRun=x;
        if(!facingRight && endRun>x)endRun=x;
        float duration=kikiAbs(endRun-x)/330.0;
        if(duration<0.25)duration=0.25;
        setentityvar(actor,"kiki_bonus_exit",tick);
        setentityvar(actor,"kiki_escape_right",facingRight);
        setentityvar(actor,"kiki_escape_from",x);
        setentityvar(actor,"kiki_escape_to",endRun);
        setentityvar(actor,"kiki_escape_z",z);
        setentityvar(actor,"kiki_escape_run_time",duration);
        changeentityproperty(actor,"invincible",1);
        escaping=tick;
    }
    if(escaping!=NULL()){
        float elapsed=(tick-escaping)*1.0/speed;
        float runTime=getentityvar(actor,"kiki_escape_run_time");
        float runTo=getentityvar(actor,"kiki_escape_to");
        float ground=getentityvar(actor,"kiki_escape_z");
        int facingRight=getentityvar(actor,"kiki_escape_right");
        float xpos;
        float altitude=0;
        int done=0;
        int animation=openborconstant("ANI_FOLLOW1");
        if(elapsed<runTime){
            float origin=getentityvar(actor,"kiki_escape_from");
            xpos=origin+(runTo-origin)*elapsed/runTime;
        }else{
            float jump=(elapsed-runTime)/0.6;
            if(jump>=1){jump=1;done=1;}
            float outside=facingRight ? right+100 : left-100;
            xpos=runTo+(outside-runTo)*jump;
            altitude=580*jump*(1-jump)+55*jump;
            animation=openborconstant("ANI_FOLLOW2");
        }
        changeentityproperty(actor,"direction",facingRight);
        kikiSetAnimation(actor,animation);
        changeentityproperty(actor,"position",xpos,ground,altitude);
        if(done || elapsed>4)kikiReleaseLanding(actor);
        return;
    }

    // Traverse the whole walkable landing in a changing zigzag, honoring the
    // actual marble bounds at every depth instead of pushing toward a corner.
    float dt=(tick-getentityvar(actor,"kiki_patrol_tick"))*1.0/speed;
    setentityvar(actor,"kiki_patrol_tick",tick);
    if(dt<=0)return;
    if(dt>0.08)dt=0.08;
    void hit=getentityvar(actor,"kiki_bonus_hit_tick");
    if(hit!=NULL() && tick-hit<speed/5)return;
    int waypoint=getentityvar(actor,"kiki_patrol_step");
    float fraction=0.85;
    float targetZ=scroll+350;
    if(waypoint==1){fraction=0.12;targetZ=scroll+215;}
    else if(waypoint==2){fraction=0.88;targetZ=scroll+245;}
    else if(waypoint==3){fraction=0.15;targetZ=scroll+395;}
    else if(waypoint==4){fraction=0.48;targetZ=scroll+205;}
    else if(waypoint==5){fraction=0.88;targetZ=scroll+405;}
    float targetX=kikiPatrolX(fraction,targetZ,left,right);
    float dx=targetX-x;
    float dz=targetZ-z;
    float distance=kikiAbs(dx);
    if(kikiAbs(dz)*1.5>distance)distance=kikiAbs(dz)*1.5;
    if(distance<10 || tick-getentityvar(actor,"kiki_patrol_since")>3*speed){
        setentityvar(actor,"kiki_patrol_step",(waypoint+1)%6);
        setentityvar(actor,"kiki_patrol_since",tick);
        return;
    }
    float step=235*dt;
    if(step>distance)step=distance;
    float nextZ=z+dz*step/distance;
    if(nextZ<scroll+180)nextZ=scroll+180;
    if(nextZ>scroll+425)nextZ=scroll+425;
    float nextX=x+dx*step/distance;
    if(nextX<left+24)nextX=left+24;
    if(nextX>right-24)nextX=right-24;
    nextX=ascentBound(nextX,nextZ);
    if(kikiAbs(dx)>2)changeentityproperty(actor,"direction",dx>0);
    kikiSetAnimation(actor,openborconstant("ANI_WALK"));
    changeentityproperty(actor,"position",nextX,nextZ,0);
}

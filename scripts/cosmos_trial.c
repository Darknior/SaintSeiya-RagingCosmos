#import "data/scripts/library/sanctuary_stars.c"
#import "data/scripts/library/dialog_players.c"

// Story branches play one material. Standalone practice plays all six.
int trialMaterial()
{
    void branch=openborvariant("current_branch");
    int n;
    for(n=1;n<=6;n++){
        if(branch=="trial"+n)return n;
    }
    return 0;
}

void materialName(int n,int fr)
{
    if(n==1)return fr ? "PIERRE" : "STONE";
    if(n==2)return fr ? "GRANIT" : "GRANITE";
    if(n==3)return "BRONZE";
    if(n==4)return fr ? "ACIER" : "STEEL";
    if(n==5)return fr ? "OR" : "GOLD";
    return fr ? "DIAMANT" : "DIAMOND";
}

void trialText(int y, int font, void msg)
{
    drawstring(432-strwidth(msg,font)/2,y,font,msg,11000);
}

void meter(int x, int power, int goal)
{
    // Keep the entire frame below the native life and Cosmos bars.
    int bottom=410;
    int height=trunc(power*2.8+0.5);
    int y=bottom-trunc(goal*2.8+0.5);
    drawbox(x-5,125,44,290,9000,rgbcolor(8,6,24));
    drawbox(x-3,127,40,286,9001,rgbcolor(179,135,51));
    drawbox(x-2,128,38,284,9002,rgbcolor(255,235,153));
    drawbox(x,130,34,280,9003,rgbcolor(8,13,51));
    int i;
    if(height>0){
        void fill=getlocalvar("blueMeter");
        if(fill==NULL()){
            fill=loadsprite("data/sprites/cosmos-trial/cosmos-meter.png");
            setlocalvar("blueMeter",fill);
        }
        changedrawmethod(NULL(),"reset",1);
        changedrawmethod(NULL(),"enabled",1);
        changedrawmethod(NULL(),"clip",x,bottom-height,34,height);
        drawsprite(fill,x,130,9004);
        changedrawmethod(NULL(),"reset",1);
        if(height>4)drawbox(x,bottom-height+2,34,3,9005,rgbcolor(30,216,255),1);
        drawbox(x,bottom-height,34,2,9006,rgbcolor(215,255,255));
    }
    for(i=1;i<10;i++)drawbox(x,bottom-i*28,34,1,9008,rgbcolor(9,8,47),6);
    drawbox(x-9,y-3,52,7,9010,rgbcolor(48,6,29));
    drawbox(x-8,y-2,50,5,9011,rgbcolor(255,26,38));
    drawbox(x-8,y-2,50,1,9012,rgbcolor(255,189,145));
}

void trialStone(int x,int y,int style)
{
    void slab=getlocalvar("slab"+style);
    if(slab==NULL()){
        slab=loadsprite("data/sprites/cosmos-trial/slab"+style+".png");
        if(slab==NULL())return;
        setlocalvar("slab"+style,slab);
    }
    drawsprite(slab,x,y+2,8100);
}

// The two rows of fracture sites are the pivots of the matching slab fragments.
void trialFragments(int center,int round,int h,float t)
{
    int i;
    for(i=0;i<42;i++){
        int chip=i>=28;
        int n=i%28;
        void key="shard"+round+"-"+n;
        void piece=getlocalvar(key);
        if(piece==NULL()){
            piece=loadsprite("data/sprites/cosmos-trial/shards/"+round+"-"+n+".png");
            if(piece==NULL())continue;
            setlocalvar(key,piece);
        }
        int offset=(n%14)*20-130;
        int vx=(offset<0 ? -1 : 1)*(32+(i*53+round*17)%112+(chip ? 84 : 0));
        int lift=85+(i*79+round*43)%182+(chip ? 79 : 0);
        int px=center+offset+trunc(vx*t);
        int py=309-h+trunc(h*(n<14 ? 0.26 : 0.72))+trunc(610*t*t-lift*t);
        int angle=trunc(t*(122+(i*71)%370))%360;
        if(i%2)angle=(360-angle)%360;
        int size=chip ? 48+(i*37)%57 : 256;
        changedrawmethod(NULL(),"enabled",1);
        changedrawmethod(NULL(),"centerx",32);
        changedrawmethod(NULL(),"centery",32);
        changedrawmethod(NULL(),"scalex",size);
        changedrawmethod(NULL(),"scaley",size);
        changedrawmethod(NULL(),"rotate",angle);
        drawsprite(piece,px,py,chip ? 8135 : 8120);
    }
    changedrawmethod(NULL(),"reset",1);
}
void trialDust(float fall,int center,int base)
{
    int frame=trunc(fall*25);
    if(frame>=21)return;
    void key="breakDust"+frame;
    void puff=getlocalvar(key);
    if(puff==NULL()){
        puff=loadsprite("data/sprites/cosmos-trial/dust"+frame+".png");
        if(puff==NULL())return;
        setlocalvar(key,puff);
    }
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"alpha",1);
    drawsprite(puff,center-192,base-101,8130);
    changedrawmethod(NULL(),"reset",1);
}

// Continue the fluted shafts below the relief, then seat the foot at screen bottom.
void trialPedestal(void pillar,int x)
{
    int side;
    int row;
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"clip",x,299,354,106);
    drawsprite(pillar,x,281,8000);
    for(side=0;side<2;side++){
        int edge=x+(side ? 294 : 25);
        for(row=0;row<2;row++){
            changedrawmethod(NULL(),"clip",edge,405+row*27,35,27);
            drawsprite(pillar,x,316+row*27,8000);
        }
    }
    changedrawmethod(NULL(),"clip",x,459,354,27);
    drawsprite(pillar,x,335,8000);
    changedrawmethod(NULL(),"reset",1);
    drawbox(x+58,405,238,54,8001,rgbcolor(34,18,34));
    drawbox(x+59,406,236,52,8002,rgbcolor(176,106,38));
    drawbox(x+60,407,234,50,8003,rgbcolor(255,215,119));
    drawbox(x+61,408,232,48,8004,rgbcolor(9,11,40));
}

void trialAltar(int round, float fall, int shift)
{
    void pillar=getlocalvar("pillar"+round);
    if(pillar==NULL()){
        void suffix="";
        if(round!=6)suffix=""+round;
        pillar=loadsprite("data/sprites/cosmos-trial/pedestal"+suffix+".png");
        setlocalvar("pillar"+round,pillar);
    }
    changedrawmethod(NULL(),"reset",1);
    if(pillar!=NULL())trialPedestal(pillar,shift+255);
    int h=30+round*2;
    if(fall<0)trialStone(shift+293,307-h,round);
    else if(fall<0.85){
        trialFragments(shift+432,round,h,fall);
        trialDust(fall,shift+432,307-h/2);
        if(fall<0.07)drawbox(shift+278,138,308,245,8200,rgbcolor(255,241,172),6);
    }
}

int nextChampion(int start)
{
    int i;
    for(i=start;i<4;i++){
        if(getplayerproperty(i,"entity")!=NULL())return i;
    }
    return -1;
}

// Mouth anchors relative to the centre of each pose and its top edge.
void trialShout(void name,int frame,int center,int top,float age)
{
    int x=0;
    int y=0;
    if(name=="seiya" && age<0.97){
        x=frame==3 ? -3 : (frame==2 ? 3 : (frame==1 ? 10 : 8));
        y=frame==3 ? 124 : 92;
    }
    if(name=="shiryu" && age<1.74){
        x=frame==3 ? 3 : (frame==2 ? 8 : (frame==1 ? 12 : 10));
        y=frame==3 ? 102 : (frame==2 ? 97 : 92);
    }
    if(name=="hyoga" && age>=0.05 && age<1.15){
        x=frame==3 ? 3 : (frame==2 ? 8 : (frame==1 ? 12 : 8));
        y=frame==3 ? 114 : (frame==2 ? 96 : 92);
    }
    if(name=="shun" && age<0.35){
        x=frame==3 ? 0 : (frame==2 ? 4 : 10);
        y=frame==3 ? 104 : (frame==2 ? 93 : 86);
    }
    if(name=="ikki" && age<0.56){
        x=frame==3 ? 1 : (frame==2 ? 6 : 13);
        y=frame==3 ? 122 : (frame==2 ? 95 : 90);
    }
    if(!y)return;
    if(frame==4){
        x=0;
        y=108;
        if(name=="shiryu")y=95;
        if(name=="hyoga")y=105;
        if(name=="shun")y=97;
        if(name=="ikki")y=99;
    }
    void mouth=getlocalvar("shout");
    if(mouth==NULL()){
        mouth=loadsprite("data/sprites/cosmos-trial/shout.png");
        setlocalvar("shout",mouth);
    }
    if(mouth!=NULL())drawsprite(mouth,center+x-6,top+y-3,7951);
}

void trialPose(void hero,int center,float age,int voiced,int stopRound,int breath)
{
    void name=getentityproperty(hero,"defaultname");
    int frame=0;
    if(age>=0 && age<0.92){
        frame=1;
        if(age>=0.10)frame=2;
        if(age>=0.30)frame=stopRound ? 4 : 3;
    }
    void key="chop"+name+frame;
    void sprite=getlocalvar(key);
    if(sprite==NULL()){
        sprite=loadsprite("data/sprites/cosmos-trial/"+name+"-"+frame+".png");
        if(sprite==NULL())return;
        setlocalvar(key,sprite);
        int count=getlocalvar("poses");
        if(count==NULL())count=0;
        setlocalvar("asset"+count,sprite);
        setlocalvar("poses",count+1);
    }
    changedrawmethod(NULL(),"reset",1);
    int top=frame==3 ? 102 : 115;
    if(age<0)top+=breath;
    if(frame==4){
        // First opaque row at the centre of each slab. Hand ends at row 175.
        int rim=4;
        if(stopRound==1)rim=3;
        if(stopRound==3 || stopRound==5)rim=5;
        if(stopRound==6)rim=6;
        top=309-(30+stopRound*2)+rim-176;
    }
    drawsprite(sprite,center-136,top,7950);
    if(voiced && age>=0)trialShout(name,frame,center,top,age);
    if(frame==3){
        // Keep the striking wrist in front of the slab, behind flying debris.
        changedrawmethod(NULL(),"enabled",1);
        changedrawmethod(NULL(),"clip",center-22,264,40,64);
        drawsprite(sprite,center-136,top,8110);
        changedrawmethod(NULL(),"reset",1);
    }
}

int trialLane(int active,int center,int round,int now,int start,int prev,int hz,int fr)
{
    void hero=getplayerproperty(active,"entity");
    if(hero==NULL())return 1;
    int hit=getlocalvar("hit"+active);
    if(hit==NULL())hit=-1;
    int goal=36+round*9;
    float power=getlocalvar("power"+active);
    if(power==NULL())power=0;
    void msg="";
    if(getlocalvar("pts"+active)==NULL())setlocalvar("pts"+active,0);
    int taps=playerkeys(active,1,"attack");
    int strike=playerkeys(active,1,"jump");
    int remain=start+10*hz-now;
    if(prev==NULL() || prev<start)prev=start;
    if(now>=start && hit<0){
        power=power-(now-prev)*8.0/hz;
        if(power<0)power=0;
        if(taps && getlocalvar("tapTick"+active)!=now){power=power+6.0;setlocalvar("tapTick"+active,now);}
        if(power>100)power=100;
        setlocalvar("power"+active,power);
        if(strike || remain<=0){
            hit=now;
            setlocalvar("voiced"+active,0);
            if(strike && remain>0){
                void fighter=getentityproperty(hero,"defaultname");
                int voice=-1;
                if(fighter=="hyoga")voice=getlocalvar("hyogaStrike");
                if(fighter=="seiya")voice=getlocalvar("seiyaStrike");
                if(fighter=="shun")voice=getlocalvar("shunStrike");
                if(fighter=="shiryu")voice=getlocalvar("shiryuStrike");
                if(fighter=="ikki")voice=getlocalvar("ikkiStrike");
                if(voice>=0)setlocalvar("voiced"+active,playsample(voice,0,100,100,100,0)>=0);
            }
            setlocalvar("hit"+active,hit);
            setlocalvar("win"+active,remain>0 && power>=goal);
            setlocalvar("impact"+active,0);

        }
    }
    float age=-1.0;
    if(hit>=0)age=(now-hit)*1.0/hz;
    int stopRound=0;
    if(hit>=0 && !getlocalvar("win"+active))stopRound=round;
    // Ease in and out over four pixels, offset each player in co-op.
    int breath=0;
    if(hit<0){
        int cycle=trunc(hz*2.4);
        float phase=((now+trunc(active*hz*0.57))%cycle)*2.0/cycle;
        if(phase>1.0)phase=2.0-phase;
        breath=2-trunc(4.0*phase*phase*(3.0-2.0*phase)+0.5);
    }
    trialPose(hero,center,age,getlocalvar("voiced"+active),stopRound,breath);
    float fall=-1.0;
    if(age>=0.30){
        int win=getlocalvar("win"+active);
        if(!getlocalvar("impact"+active)){
            setlocalvar("impact"+active,1);
            int sample=getlocalvar("miss");
            if(win)sample=getlocalvar("smash"+round);
            if(sample>=0)playsample(sample,0,100,100,100,0);
            if(win){
                setlocalvar("pts"+active,getlocalvar("pts"+active)+round*1000);
                if(trialMaterial())changeplayerproperty(active,"score",getplayerproperty(active,"score")+round*1000);
            }
        }
        if(win)fall=age-0.30;
        msg=win ? (fr ? "BRAVO !" : "EXCELLENT!") : (fr ? "ECHEC" : "FAILED");
        drawstring(center-strwidth(msg,7)/2,97,7,msg,11001);
    }
    trialAltar(round,fall,center-432);
    if(center<=432)meter(center==432 ? 145 : 12,trunc(power),goal);
    if(center>=432)meter(center==432 ? 685 : 818,trunc(power),goal);
    void label="P"+(active+1)+"   "+getentityproperty(hero,"name")+"    "+getlocalvar("pts"+active)+" PTS";

    drawstring(center-strwidth(label,0)/2,421,0,label,11000);
    return hit>=0 && now-hit>=2*hz;
}

void releaseTrialSky()
{
    if(getlocalvar("ridge")!=NULL())free(getlocalvar("ridge"));
    if(getlocalvar("drift")!=NULL())free(getlocalvar("drift"));
    setlocalvar("ridge",NULL());
    setlocalvar("drift",NULL());
    if(getlocalvar("movingClouds")!=NULL())free(getlocalvar("movingClouds"));
    if(getlocalvar("fixedTerrace")!=NULL())free(getlocalvar("fixedTerrace"));
    if(getlocalvar("trialSkySprite")!=NULL())free(getlocalvar("trialSkySprite"));
    setlocalvar("movingClouds",NULL());
    setlocalvar("fixedTerrace",NULL());
    setlocalvar("trialSkySprite",NULL());
}

void trialBird(int frame,int x,int y,int size)
{
    if(x<85 || x>718)return;
    void key="skyBird"+frame;
    void bird=getlocalvar(key);
    if(bird==NULL()){
        bird=loadsprite("data/bgs/temple2A-road/fauna/bird-"+frame+".png");
        if(bird==NULL())return;
        setlocalvar(key,bird);
    }
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"scalex",size);
    changedrawmethod(NULL(),"scaley",size);
    drawsprite(bird,x,y,7705);
    changedrawmethod(NULL(),"reset",1);
}

void trialFlock(float t,int theme)
{
    int i;
    float phase=t+(theme-1)*0.63;
    int lead=(trunc(phase*87)+228)%1050;
    for(i=0;i<3;i++){
        int x=lead-34*i;
        int y=99+i*9+trunc(10*sin(phase*1.35-i*0.52));
        trialBird(trunc(t*(10+i)+2*i)%6,x,y,245-26*i);
    }
    int solo=(trunc(phase*112)+425)%1220;
    trialBird(trunc(t*13)%6,solo,38+trunc(13*sin(phase*1.6)),170);
}

void trialSun(int tick,int theme)
{
    if(theme>3)return;
    float age=(tick-getlocalvar("sunStart"))*1.0/openborvariant("game_speed");
    if(age>=2.0)return;
    float fade=1.0;
    if(age>0.45)fade=(2.0-age)/1.55;
    int light=trunc(180*fade*fade*(3.0-2.0*fade));
    if(light<=0)return;
    void flare=getlocalvar("trialFlare");
    if(flare==NULL()){
        flare=loadsprite("data/bgs/temple2A-road/sunlights.png");
        if(flare==NULL())return;
        setlocalvar("trialFlare",flare);
    }
    int x=theme==1 ? 322 : (theme==2 ? 532 : 329);
    int y=theme==1 ? 110 : (theme==2 ? 107 : 117);
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"alpha",1);
    changedrawmethod(NULL(),"scalex",340);
    changedrawmethod(NULL(),"scaley",340);
    changedrawmethod(NULL(),"tintmode",2);
    changedrawmethod(NULL(),"tintcolor",rgbcolor(light,light,light));
    drawsprite(flare,x-757,y-122,8205);
    changedrawmethod(NULL(),"reset",1);
}

void trialSky(int tick,int theme)
{
    if(getlocalvar("skyTheme")!=theme){
        releaseTrialSky();
        void suffix="";
        if(theme!=6)suffix=""+theme;
        setlocalvar("trialSkySprite",loadsprite("data/sprites/cosmos-trial/sky"+suffix+".png"));
        setlocalvar("movingClouds",loadsprite("data/sprites/cosmos-trial/clouds"+suffix+".png"));
        setlocalvar("fixedTerrace",loadsprite("data/sprites/cosmos-trial/terrace"+suffix+".png"));
        setlocalvar("ridge",loadsprite("data/sprites/cosmos-trial/ridge"+suffix+".png"));
        setlocalvar("drift",loadsprite("data/sprites/cosmos-trial/drift"+suffix+".png"));
        setlocalvar("skyTheme",theme);
        setlocalvar("sunStart",tick);
    }
    void clouds=getlocalvar("movingClouds");
    void terrace=getlocalvar("fixedTerrace");
    drawsprite(getlocalvar("trialSkySprite"),0,0,7650);
    if(theme==6){
        int ms=trunc(tick*1000.0/openborvariant("game_speed"));
        drawSanctuaryStar(230,37,ms,3180,160,7670);
        drawSanctuaryStar(307,41,ms,4120,1970,7670);
        drawSanctuaryStar(550,27,ms,3720,1180,7670);
        drawSanctuaryStar(648,14,ms,4630,420,7670);
        drawSanctuaryStar(196,94,ms,4390,2880,7670);
        drawSanctuaryStar(376,78,ms,3210,1740,7670);
        drawSanctuaryStar(524,103,ms,3540,70,7670);
        drawSanctuaryStar(385,129,ms,3840,2670,7670);
        drawSanctuaryStar(465,153,ms,4270,3490,7670);
        drawSanctuaryStar(490,187,ms,3870,2210,7670);
        drawSanctuaryStar(188,22,ms,3460,960,7670);
        drawSanctuaryStar(291,10,ms,3920,3260,7670);
        drawSanctuaryStar(280,33,ms,3010,1550,7670);
        drawSanctuaryStar(510,18,ms,3680,580,7670);
        drawSanctuaryStar(597,11,ms,3230,2520,7670);
        drawSanctuaryStar(635,47,ms,4080,2140,7670);
        drawSanctuaryStar(467,69,ms,3550,1430,7670);
        drawSanctuaryStar(684,99,ms,3370,3090,7670);
        drawSanctuaryStar(553,126,ms,3140,760,7670);
        drawSanctuaryStar(304,170,ms,3620,2070,7670);
    }
    int dx=trunc(tick*7.6/openborvariant("game_speed"))%864;
    drawsprite(clouds,-dx,0,7700);
    drawsprite(clouds,864-dx,0,7700);
    trialFlock(tick*1.0/openborvariant("game_speed"),theme);
    drawsprite(getlocalvar("ridge"),138,137,7710);
    int nearX=trunc(tick*19.0/openborvariant("game_speed"))%864;
    drawsprite(getlocalvar("drift"),-nearX,216,7730);
    drawsprite(getlocalvar("drift"),864-nearX,216,7730);
    changedrawmethod(NULL(),"reset",1);
    drawsprite(terrace,0,-4,7750);
    trialSun(tick,theme);
}

void trialFire(int x,int frame)
{
    void fire=getlocalvar("fire"+frame);
    if(fire==NULL()){
        fire=loadsprite("data/sprites/cosmos-trial/fire"+frame+".png");
        setlocalvar("fire"+frame,fire);
    }
    if(fire!=NULL())drawsprite(fire,x-20,235,7800);
    // Match each brazier frame to a broken streak of light on the marble.
    void glint=getlocalvar("glint"+frame);
    if(glint==NULL()){
        glint=loadsprite("data/sprites/cosmos-trial/glint"+frame+".png");
        if(glint==NULL())return;
        setlocalvar("glint"+frame,glint);
    }
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"alpha",1);
    drawsprite(glint,x-32,380,7790);
    changedrawmethod(NULL(),"reset",1);
}

void main()
{
    if(openborvariant("game_paused"))return;
    changeopenborvariant("game_time",40000);
    int tick=openborvariant("elapsed_time");
    changedrawmethod(NULL(),"reset",1);
    int theme=getlocalvar("round");
    if(theme==NULL())theme=trialMaterial();
    trialSky(tick,theme ? theme : 1);
    trialFire(72,trunc(tick*14.0/openborvariant("game_speed"))%12);
    trialFire(791,(5+trunc(tick*16.0/openborvariant("game_speed")))%12);
    int now=openborvariant("elapsed_time");
    int hz=openborvariant("game_speed");
    int fr=getglobalvar("ui_lang")==1;
    int material=trialMaterial();
    int active=getlocalvar("champion");
    if(active==NULL()){
        active=nextChampion(0);
        if(active<0){
            trialText(30,7,"TEST YOUR MIGHT");
            trialText(207,7,fr ? "Appuyez sur START" : "Press START");
            return;
        }
        setlocalvar("champion",active);
        setlocalvar("round",material ? material : 1);
        setlocalvar("start",now+3*hz);
        setlocalvar("partner",-1);
        if(!material || material==1)setlocalvar("smash1",loadsample("data/sounds/cosmos-trial/impact-stone.wav"));
        if(!material || material==2)setlocalvar("smash2",loadsample("data/sounds/cosmos-trial/impact-granite.wav"));
        if(!material || material==3)setlocalvar("smash3",loadsample("data/sounds/cosmos-trial/impact-bronze.wav"));
        if(!material || material==4)setlocalvar("smash4",loadsample("data/sounds/cosmos-trial/impact-steel.wav"));
        if(!material || material==5)setlocalvar("smash5",loadsample("data/sounds/cosmos-trial/impact-gold.wav"));
        if(!material || material==6)setlocalvar("smash6",loadsample("data/sounds/cosmos-trial/impact-diamond.wav"));
        setlocalvar("seiyaStrike",loadsample("data/chars/seiya/sounds/attack.wav"));
        setlocalvar("shunStrike",loadsample("data/chars/shun/sounds/attack2.wav"));
        setlocalvar("shiryuStrike",loadsample("data/chars/shiryu/sounds/attack8.wav"));
        setlocalvar("ikkiStrike",loadsample("data/chars/ikki/sounds/attack2.wav"));
        setlocalvar("hyogaStrike",loadsample("data/chars/hyoga/sounds/attack9.wav"));
        setlocalvar("miss",loadsample("data/sounds/cosmos-trial/impact-miss.wav"));
    }
    int start=getlocalvar("start");
    int round=getlocalvar("round");
    int partner=getlocalvar("partner");
    if(active>=0 && now<start && (material || round==1)){
        partner=nextChampion(active+1);
        setlocalvar("partner",partner);
    }
    int dual=partner>=0;
    int i;
    for(i=0;i<4;i++){
        void actor=getplayerproperty(i,"entity");
        if(actor==NULL())continue;
        int mirror=dual && i==partner;
        int x=dual ? (mirror ? 657 : 207) : 402;
        changedrawmethod(actor,"enabled",1);
        changedrawmethod(actor,"scalex",0);
        changedrawmethod(actor,"scaley",0);
        changeentityproperty(actor,"position",x,402,0);
        changeentityproperty(actor,"velocity",0,0,0);
        changeentityproperty(actor,"direction",!mirror);
        if(getentityproperty(actor,"animationid")!=openborconstant("ANI_IDLE"))idleDialoguePlayer(actor);
    }
    trialText(30,7,"TEST YOUR MIGHT");
    if(active<0){
        trialText(106,7,fr ? "RESULTATS" : "RESULTS");
        for(i=0;i<4;i++){
            if(getlocalvar("pts"+i)!=NULL())trialText(175+i*47,7,"P"+(i+1)+"   "+getlocalvar("pts"+i)+" PTS");
        }
        if(material){
            if(now>=start){
                int destination=material*2;

                jumptobranch("temple"+destination,1);
            }
            return;
        }
        trialText(395,0,fr ? "ATTAQUE : rejouer    START : menu pause" : "ATTACK : retry    START : pause menu");
        if(now>=start){
            for(i=0;i<4;i++){
                if(getplayerproperty(i,"entity")!=NULL() && playerkeys(i,1,"attack")){
                    jumptobranch("cosmos_trial",1);
                    return;
                }
            }
        }
        return;
    }
    int prev=getlocalvar("prev");
    setlocalvar("prev",now);
    int done=trialLane(active,dual ? 237 : 432,round,now,start,prev,hz,fr);
    if(dual){
        int otherDone=trialLane(partner,627,round,now,start,prev,hz,fr);
        if(!otherDone)done=0;
    }
    int clock=10;
    if(now>=start)clock=10-trunc((now-start)*1.0/hz);
    if(clock<0)clock=0;
    int timerX=dual ? 432 : 610;
    void title=materialName(round,fr);
    drawstring(timerX-strwidth(title,0)/2,67,0,title,11000);
    drawbox(timerX-28,88,56,31,10000,rgbcolor(205,153,67));
    drawbox(timerX-26,90,52,27,10001,rgbcolor(10,9,38));
    drawstring(timerX-strwidth(""+clock,7)/2,96,7,""+clock,11000);
    void msg=fr ? "ATTAQUE : charger    SAUT : frapper" : "ATTACK : charge    JUMP : strike";
    if(now<start)msg=fr ? "Prepare-toi !" : "Get ready!";
    drawbox(206,442,452,34,10000,rgbcolor(6,7,30));
    drawbox(206,442,452,1,10001,rgbcolor(236,192,103));
    trialText(453,0,msg);
    if(done){
        for(i=0;i<4;i++){
            setlocalvar("power"+i,0);
            setlocalvar("hit"+i,-1);
        }
        if(material || round==6){
            int who=nextChampion((dual ? partner : active)+1);
            setlocalvar("champion",who);
            setlocalvar("partner",-1);
            setlocalvar("round",material ? material : 1);
            setlocalvar("start",now+(who<0 ? (material ? 4 : 1) : 3)*hz);
        }else{
            setlocalvar("round",round+1);
            setlocalvar("start",now+2*hz);
        }
    }
}

void ondestroy()
{
    int i;
    for(i=0;i<getlocalvar("poses");i++)free(getlocalvar("asset"+i));
    for(i=1;i<=6;i++){
        void pillar=getlocalvar("pillar"+i);
        if(pillar!=NULL())free(pillar);
    }
    if(getlocalvar("blueMeter")!=NULL())free(getlocalvar("blueMeter"));
    if(getlocalvar("trialFlare")!=NULL())free(getlocalvar("trialFlare"));
    if(getlocalvar("shout")!=NULL())free(getlocalvar("shout"));
    for(i=0;i<6;i++){
        void bird=getlocalvar("skyBird"+i);
        if(bird!=NULL())free(bird);
    }
    for(i=0;i<21;i++){
        void puff=getlocalvar("breakDust"+i);
        if(puff!=NULL())free(puff);
    }
    releaseTrialSky();
    for(i=0;i<12;i++){
        void flame=getlocalvar("fire"+i);
        if(flame!=NULL())free(flame);
        void reflection=getlocalvar("glint"+i);
        if(reflection!=NULL())free(reflection);
    }
    for(i=1;i<=6;i++){
        int j;
        for(j=0;j<28;j++){
            void piece=getlocalvar("shard"+i+"-"+j);
            if(piece!=NULL())free(piece);
        }
        void slab=getlocalvar("slab"+i);
        if(slab!=NULL())free(slab);
    }
    for(i=1;i<=6;i++){
        int snd=getlocalvar("smash"+i);
        if(snd!=NULL() && snd>=0)unloadsample(snd);
    }
    if(getlocalvar("seiyaStrike")!=NULL() && getlocalvar("seiyaStrike")>=0)unloadsample(getlocalvar("seiyaStrike"));
    if(getlocalvar("shunStrike")!=NULL() && getlocalvar("shunStrike")>=0)unloadsample(getlocalvar("shunStrike"));
    if(getlocalvar("shiryuStrike")!=NULL() && getlocalvar("shiryuStrike")>=0)unloadsample(getlocalvar("shiryuStrike"));
    if(getlocalvar("ikkiStrike")!=NULL() && getlocalvar("ikkiStrike")>=0)unloadsample(getlocalvar("ikkiStrike"));
    if(getlocalvar("hyogaStrike")!=NULL() && getlocalvar("hyogaStrike")>=0)unloadsample(getlocalvar("hyogaStrike"));
    if(getlocalvar("miss")!=NULL() && getlocalvar("miss")>=0)unloadsample(getlocalvar("miss"));
}


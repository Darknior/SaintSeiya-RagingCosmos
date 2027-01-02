#import "data/bgs/temple2C-road/bounds.c"

void main()
{
    void self=getlocalvar("self");
    if(getlocalvar("attacktype")==openborconstant("ATK_TIMEOVER"))return;
    int maximum=getentityproperty(self,"maxhealth");
    int damaged=getentityproperty(self,"health")<maximum;
    changeentityproperty(self,"health",maximum);
    if(!damaged || getentityvar(self,"kiki_bonus_start")==NULL() ||
       getentityvar(self,"kiki_bonus_exit")!=NULL())return;
    int hits=getentityvar(self,"kiki_bonus_hits");
    if(hits>=4)return;

    int roll=rand()%100;
    if(roll<0)roll+=100;
    void item="coincd";
    if(roll<12)item="apple";
    else if(roll<22)item="bananaff";
    else if(roll<32)item="grape";
    else if(roll<55)item="cosmos-stars";
    else if(roll<65)item="time";
    else if(roll<80)item="coincd";
    else if(roll<90)item="colarcd";
    else item="helmet";

    // Keep every gift on the accessible part of the landing, in front of Kiki.
    float z=getentityproperty(self,"z")+12+hits*4;
    float scroll=openborvariant("ypos");
    if(z>scroll+438)z=scroll+438;
    if(z<scroll+164)z=scroll+164;
    float x=getentityproperty(self,"x")+(hits%2==0 ? -12 : 12);
    float left=openborvariant("xpos")+24;
    if(x<left)x=left;
    if(x>left+openborvariant("hresolution")-48)x=left+openborvariant("hresolution")-48;
    x=ascentBound(x,z);

    clearspawnentry();
    setspawnentry("name",item);
    setentityvar(self,"kiki_bonus_hits",hits+1);
    setentityvar(self,"kiki_bonus_hit_tick",openborvariant("elapsed_time"));
    void reward=spawn();
    if(reward==NULL())return;
    changeentityproperty(reward,"position",x,z,30);
    changeentityproperty(reward,"direction",getentityproperty(self,"direction"));
    tossentity(reward,1,0,0);
}

// Reserved spawn heights: 1500 (left exit) and 1700 (right exit).
// Keep the real enemy in the wave, without a hurtbox or shadow on the stairs.
int updateTempleExit(void actor,int ms,int temple,int ready)
{
    if(getentityvar(actor,"doorDone") || getentityproperty(actor,"dead"))return 0;
    int side=getentityvar(actor,"doorSide");
    if(!side){
        float marker=getentityproperty(actor,"a");
        if(marker<1400 || getentityproperty(actor,"defaultname")!="guard3c")return 0;
        side=marker>1600 ? 1 : -1;
        setentityvar(actor,"doorSide",side);
        changeentityproperty(actor,"noaicontrol",1);
        // Final foot positions are in world coordinates, independent of scrolling.
        if(temple==2){
            setentityvar(actor,"doorX",side<0 ? 1410 : 1672);
            setentityvar(actor,"doorZ",side<0 ? 421 : 460);
            setentityvar(actor,"doorDuration",side<0 ? 1760 : 1900);
        }else if(temple==4){
            setentityvar(actor,"doorX",side<0 ? 9596 : 9864);
            setentityvar(actor,"doorZ",285);
            setentityvar(actor,"doorDuration",1610);
        }else{
            setentityvar(actor,"doorX",side<0 ? 8193 : 8418);
            setentityvar(actor,"doorZ",side<0 ? 405 : 433);
            setentityvar(actor,"doorDuration",side<0 ? 1990 : 2060);
        }
    }
    void start=getentityvar(actor,"doorStart");
    if(start==NULL() && ready){
        // The Cancer guards already arrive in two different waves.
        start=ms;
        if(side>0 && temple!=4)start+=temple==2 ? 520 : 690;
        setentityvar(actor,"doorStart",start);
    }
    int x=getentityvar(actor,"doorX");
    int z=getentityvar(actor,"doorZ");
    int duration=getentityvar(actor,"doorDuration");
    if(start==NULL() || ms<start+duration){
        if(getentityproperty(actor,"animationID")!=openborconstant("ANI_FOLLOW2"))
            changeentityproperty(actor,"animation",openborconstant("ANI_FOLLOW2"));
        changeentityproperty(actor,"velocity",0,0,0);
        changeentityproperty(actor,"position",x,z,950);
        return 1;
    }
    if(!getentityvar(actor,"doorLanded")){
        // No spawn pose: go straight into the model's real stance on the paving.
        changeentityproperty(actor,"position",x,z,temple==11 ? 49 : 0);
        changeentityproperty(actor,"velocity",0,0,0);
        changeentityproperty(actor,"direction",x<openborvariant("xpos")+432);
        changeentityproperty(actor,"takeaction",NULL());
        changeentityproperty(actor,"aiflag","jumping",0);
        changeentityproperty(actor,"aiflag","drop",0);
        changeentityproperty(actor,"aiflag","attacking",0);
        changeentityproperty(actor,"animation",openborconstant("ANI_IDLE"));
        changeentityproperty(actor,"aiflag","idling",1);
        setentityvar(actor,"doorLanded",1);
        if(temple==2)setentityvar(actor,"landing_ready",1);
        if(temple==4)setentityvar(actor,"entryDone",1);
    }
    if(ms>=start+duration+140){
        changeentityproperty(actor,"noaicontrol",0);
        setentityvar(actor,"doorDone",1);
    }
    return 1;
}

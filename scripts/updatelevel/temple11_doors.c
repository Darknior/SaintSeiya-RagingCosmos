#import "data/scripts/library/temple_exit.c"

void main()
{
    if(openborvariant("game_paused"))return;
    int ms=trunc(openborvariant("elapsed_time")*1000.0/openborvariant("game_speed"));
    int i;
    for(i=0;i<openborvariant("ent_max");i++){
        void actor=getentity(i);
        if(actor==NULL() || getentityproperty(actor,"type")!=openborconstant("TYPE_ENEMY"))continue;
        updateTempleExit(actor,ms,11,1);
    }
}

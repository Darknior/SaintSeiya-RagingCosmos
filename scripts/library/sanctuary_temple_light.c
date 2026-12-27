#import "data/scripts/localization.c"
#ifndef SANCTUARY_TEMPLE_LIGHT
#define SANCTUARY_TEMPLE_LIGHT 1

void drawSanctuaryTempleLight(int temple, int x, int y, int layer)
{
    if(temple < 1 || temple > 13)return;

    // Doors are measured from the inner map origin (168, 33).
    int px=0;
    int py=0;
    if(temple==1){px=426;py=353;}
    if(temple==2){px=286;py=320;}
    if(temple==3){px=155;py=299;}
    if(temple==4){px=73;py=276;}
    if(temple==5){px=161;py=248;}
    if(temple==6){px=244;py=230;}
    if(temple==7){px=302;py=200;}
    if(temple==8){px=365;py=176;}
    if(temple==9){px=441;py=161;}
    if(temple==10){px=412;py=116;}
    if(temple==11){px=315;py=108;}
    if(temple==12){px=236;py=98;}
    if(temple==13){px=137;py=87;}
    int frame=(openborvariant("ticks")/92)%12;
    setdrawmethod(NULL(),1,256,256,0,0,0,1);
    localizationSprite("data/bgs/sanctuary-map/gold-light"+frame+".png",
                       x+px-20,y+py-31,layer);
    changedrawmethod(NULL(),"reset",1);
}
#endif

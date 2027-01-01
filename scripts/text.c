#import "data/scripts/native_localization_catalog.c"
#import "data/scripts/localization.c"
void main()
{
	void self		= getlocalvar("self");
	void text		= getentityvar(self, "text");
	int font		= getentityvar(self, "font");
	float x			= getentityproperty(self, "x");
	float y			= getentityproperty(self, "y");
	float z			= getentityproperty(self, "z");
	float xPos		= openborvariant("xpos");
	float yPos		= openborvariant("ypos");

	if(text == NULL()){text = "";}
	if(font == NULL()){font = 8;}
    if(text=="")return;
    void label=NULL();
    if(font==4 && getglobalvar("ui_lang")==1 && strinfirst(text,"HEALTH + ")==text){
        void path="data/sprites/localization/fr-text/bonus-energy-"+strright(text,9);
        label=localizationCachedSprite(path+".png",path+"-mask.png");
    }
    void canvas=NULL();
    int width;
    if(label!=NULL())width=getgfxproperty(label,"width");
    else{
        text=nativeText(text);
        width=strwidth(text,font);
    }
    if(width<1)return;
    // Composite the French accent mask at native size before scaling.
    void key="bonus:"+font+":"+text;
    canvas=getlocalvar(key);
    if(canvas==NULL()){
        canvas=allocscreen(width+4,24);
        if(canvas==NULL())return;
        clearscreen(canvas);
        changedrawmethod(NULL(),"reset",1);
        if(label!=NULL())drawspritetoscreen(label,canvas,0,0);
        else drawstringtoscreen(canvas,0,0,font,text);
        int count=getlocalvar("bonusCount");
        if(count==NULL())count=0;
        setlocalvar("bonusCanvas"+count,canvas);
        setlocalvar("bonusCount",count+1);
        setlocalvar(key,canvas);
    }
    int scale=343;
    int scaledWidth=trunc(width*scale/256);
    int left=trunc(x-xPos-scaledWidth/2);
    if(left>860-scaledWidth)left=860-scaledWidth;
    if(left<4)left=4;
    int top=trunc(z-y-yPos-5);
    int riseTicks=getentityvar(self,"pickupRise");
    if(riseTicks>0){
        int riseHeight=50;
        int age=openborvariant("elapsed_time")-getentityvar(self,"pickupStart");
        if(age>=riseTicks+getentityvar(self,"pickupHold"))return;
        if(age<riseTicks){
            float remaining=(riseTicks-age)*1.0/riseTicks;
            top-=trunc(riseHeight*(1-remaining*remaining)+0.5);
        }else top-=riseHeight;
        if(top<4)top=4;
    }
    changedrawmethod(NULL(),"reset",1);
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"scalex",scale);
    changedrawmethod(NULL(),"scaley",scale);
    changedrawmethod(NULL(),"transbg",1);
    drawscreen(canvas,left,top,z);
    changedrawmethod(NULL(),"reset",1);
}

void ondestroy()
{
    int i;
    for(i=0;i<getlocalvar("bonusCount");i++){
        void buffer=getlocalvar("bonusCanvas"+i);
        if(buffer!=NULL())free(buffer);
    }
}

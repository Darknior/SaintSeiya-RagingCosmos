#import "data/scripts/native_localization_catalog.c"
#import "data/scripts/interface_catalog.c"
#import "data/scripts/localization.c"
// Native menus and native pause are owned by OpenBOR. Only the existing How
// To Play entry is animated; language changes are a title-screen shortcut.
void uiInit()
{
    if(getglobalvar("ui_ready")!=NULL())return;
    int lang=0;int file=openfilestream("ragingcosmos-language.txt",1);
    if(file>=0){lang=getfilestreamargument(file,0,"int");closefilestream(file);}
    if(lang<0 || lang>6)lang=0;

    setglobalvar("ui_lang",lang);setglobalvar("ui_confirmed",1);setglobalvar("ui_selector",0);
    setglobalvar("ui_menu",-1);setglobalvar("ui_view",0);setglobalvar("ui_ready",1);
    localizationExport();
}
void uiSave()
{
    int file=createfilestream();filestreamappend(file,getglobalvar("ui_lang"),2);
    savefilestream(file,"ragingcosmos-language.txt");closefilestream(file);localizationExport();
}
void uiRelease()
{
    localizationRelease();
    if(getglobalvar("ui_logo_light")!=NULL())free(getglobalvar("ui_logo_light"));
    setglobalvar("ui_logo_light",NULL());
    if(getglobalvar("ui_gold_letters")!=NULL())free(getglobalvar("ui_gold_letters"));
    setglobalvar("ui_gold_letters",NULL());
    if(getglobalvar("title_text_screen")!=NULL())free(getglobalvar("title_text_screen"));
    setglobalvar("title_text_screen",NULL());
}
void uiSprite(void path,int x,int y,int layer){localizationSprite(path,x,y,layer);}
void uiText(void name,int x,int y,int layer){uiSprite("data/sprites/interface/"+locCode(getglobalvar("ui_lang"))+"/"+name+".png",x,y,layer);}
void uiClearKeys()
{
    setglobalvar("ui_key_moveleft",0);setglobalvar("ui_key_moveright",0);setglobalvar("ui_key_moveup",0);setglobalvar("ui_key_movedown",0);
    setglobalvar("ui_key_attack",0);setglobalvar("ui_key_start",0);setglobalvar("ui_key_jump",0);setglobalvar("ui_key_esc",0);
}
void uiOpenGuide()
{
    setglobalvar("ui_main_guide",1);
    setglobalvar("ui_view",2);
    setglobalvar("ui_page",0);
    setglobalvar("ui_clock",openborvariant("ticks"));
    uiClearKeys();
}

void uiRepeatMenuDirection(int player)
{
    int direction=0;
    int up=playerkeys(player,0,"moveup");
    int down=playerkeys(player,0,"movedown");
    if(up && !down)direction=1; // OpenBOR SDID_MOVEUP
    if(down && !up)direction=2; // OpenBOR SDID_MOVEDOWN
    if(!openborvariant("in_menuscreen") || openborvariant("in_level") ||
       openborvariant("in_titlescreen") || openborvariant("in_selectscreen") ||
       openborvariant("in_halloffamescreen") || getglobalvar("ui_main_guide")){
        setglobalvar("ui_repeat_dir_"+player,NULL());
        setglobalvar("ui_repeat_release_"+player,NULL());
        return;
    }

    int picker=openborvariant("in_new_game");
    int previous=getglobalvar("ui_repeat_dir_"+player);
    int released=getglobalvar("ui_repeat_release_"+player);
    int now=openborvariant("ticks");
    if(!direction){
        // Never emit movement while the input is neutral.
        if(previous && released==NULL())setglobalvar("ui_repeat_release_"+player,now);
        return;
    }

    int keys=getplayerproperty(player,"newkeys");
    if(released!=NULL())setglobalvar("ui_repeat_release_"+player,NULL());
    // A brief neutral reading must not restart the initial repeat delay.
    if(direction!=previous || (released!=NULL() && ((picker && (keys & direction)) || now-released>=120))){
        setglobalvar("ui_repeat_dir_"+player,direction);
        setglobalvar("ui_repeat_at_"+player,now+(picker ? 250 : 475));
        return;
    }

    int next=getglobalvar("ui_repeat_at_"+player);
    if(now<next){
        // Filter repeated events for the same hold, preserving actual new taps.
        if(released==NULL() && (keys & direction)){
            changeplayerproperty(player,"newkeys",keys & ~direction);
        }
        return;
    }

    // Four frames per row at 60 Hz. Keep time across frame boundaries.
    int interval=picker ? 67 : 150;
    if(!keys){
        changeplayerproperty(player,"newkeys",direction);
        // Keep a steady cadence and discard elapsed repeats after a slow frame.
        setglobalvar("ui_repeat_at_"+player,next+((now-next)/interval+1)*interval);
    }else if(keys & direction){
        setglobalvar("ui_repeat_at_"+player,picker ? next+((now-next)/interval+1)*interval : now+interval);
    }
}

void uiInput(int player)
{
    uiInit();
    uiRepeatMenuDirection(player);
    if(getglobalvar("ui_main_guide")){
        if(playerkeys(player,1,"moveleft"))setglobalvar("ui_key_moveleft",getglobalvar("ui_key_moveleft")+1);if(playerkeys(player,1,"moveright"))setglobalvar("ui_key_moveright",getglobalvar("ui_key_moveright")+1);
        if(playerkeys(player,1,"moveup"))setglobalvar("ui_key_moveup",getglobalvar("ui_key_moveup")+1);if(playerkeys(player,1,"movedown"))setglobalvar("ui_key_movedown",getglobalvar("ui_key_movedown")+1);
        if(playerkeys(player,1,"attack"))setglobalvar("ui_key_attack",getglobalvar("ui_key_attack")+1);if(playerkeys(player,1,"start"))setglobalvar("ui_key_start",getglobalvar("ui_key_start")+1);
        if(playerkeys(player,1,"jump"))setglobalvar("ui_key_jump",getglobalvar("ui_key_jump")+1);if(playerkeys(player,1,"esc"))setglobalvar("ui_key_esc",getglobalvar("ui_key_esc")+1);
        changeplayerproperty(player,"newkeys",0);return;
    }
    if(openborvariant("in_level"))return;
    if(openborvariant("in_titlescreen")){
        setglobalvar("ui_menu",-1);
        int lang=getglobalvar("ui_lang");
        if(playerkeys(player,1,"moveleft"))lang=(lang+6)%7;
        if(playerkeys(player,1,"moveright"))lang=(lang+1)%7;
        if(lang!=getglobalvar("ui_lang")){uiRelease();setglobalvar("ui_lang",lang);uiSave();}
        return;
    }
    if(openborvariant("in_menuscreen") && !openborvariant("in_options") && !openborvariant("in_new_game") && !openborvariant("in_load_game") && !openborvariant("in_start_game")){
        if(playerkeys(player,1,"moveup") || playerkeys(player,1,"movedown"))return;
        if(!playerkeys(player,1,"attack") && !playerkeys(player,1,"start"))return;
        void screen=getglobalvar("menu_text_screen");
        if(screen==NULL())return;
        uiSyncRootSelection(screen);
        if(getglobalvar("ui_menu")==2){
            uiOpenGuide();changeplayerproperty(player,"newkeys",0);
        }
    }
}
void uiGuide()
{
    int page=getglobalvar("ui_page");int old=page;int x=(openborvariant("hresolution")-800)/2;int y=(openborvariant("vresolution")-480)/2;int z=1000000300;
    int backward=getglobalvar("ui_key_moveleft")+getglobalvar("ui_key_moveup");
    int forward=getglobalvar("ui_key_moveright")+getglobalvar("ui_key_movedown")+getglobalvar("ui_key_attack");
    page=(page+forward-backward)%7;
    if(page<0)page=page+7;
    if(getglobalvar("ui_key_jump") || getglobalvar("ui_key_esc") || getglobalvar("ui_key_start")){
        setglobalvar("ui_main_guide",NULL());setglobalvar("ui_view",0);uiClearKeys();int i;for(i=0;i<4;i++)changeplayerproperty(i,"newkeys",0);return;
    }
    if(page!=old)setglobalvar("ui_clock",openborvariant("ticks"));setglobalvar("ui_page",page);
    setdrawmethod(NULL(),0,256,256,0,0,0,0);
    uiSprite("data/bgs/howto_cosmos.png",0,0,z);
    uiSprite(guideFrame(page,openborvariant("ticks")-getglobalvar("ui_clock")),35,125,z+2);
    uiText("guide-cosmos-"+page,0,0,z+3);uiClearKeys();
}
void uiPlayLocalizedOpening()
{
    int version = 1;
    if(getglobalvar("ui_lang") == 1) version = 2;
    void played = getglobalvar("ui_opening_played");
    if(played == version) return;

    int atTitle = openborvariant("in_titlescreen");
    int atMenu = openborvariant("in_menuscreen") && !openborvariant("in_level") &&
        !openborvariant("in_new_game") && !openborvariant("in_load_game") &&
        !openborvariant("in_start_game");
    if(played == NULL()){
        if(!atTitle) return;
    }else if(atTitle || !atMenu){
        return;
    }

    setglobalvar("ui_opening_played", version);
    int playback;
    if(version == 2){
        playback = playwebm("data/scenes/opening-fr.webm", 0);
    }else{
        playback = playwebm("data/scenes/opening.webm", 0);
    }
    if(playback == -1){
        // Poll input once more so the skip press cannot also open the native menu.
        playwebm("data/scenes/opening-return-title.webm", 1);
    }
    playmusic("data/music/remix", 1, 0);
}

// Build a transparent glyph layer once. Keep the credits sky and the logo above it out.
void uiGoldLetters()
{
    void letters=getglobalvar("ui_gold_letters");
    if(letters!=NULL())return letters;
    void plate=localizationCachedSprite("data/bgs/logo.png",NULL());
    if(plate==NULL())return NULL();
    void sample=allocscreen(282,20);
    letters=allocscreen(282,20);
    if(sample==NULL() || letters==NULL()){
        if(sample!=NULL())free(sample);
        if(letters!=NULL())free(letters);
        return NULL();
    }
    clearscreen(sample);
    clearscreen(letters);
    drawspritetoscreen(plate,sample,-293,-90);
    int rm=rgbcolor(255,0,0);
    int gm=rgbcolor(0,255,0);
    int bm=rgbcolor(0,0,255);
    int common=rm & gm & bm;
    rm=rm-common;gm=gm-common;bm=bm-common;
    int x;int row;
    for(row=0;row<20;row++){
        // Exclude the credits flare touching the outer curve of the C.
        int cEdge=140;
        if(row<4)cEdge=148-row*2;
        else if(row<6)cEdge=141;
        else if(row>=17)cEdge=144+(row-17);
        else if(row>=15)cEdge=142+(row-15);
        else if(row>=13)cEdge=141;
        for(x=0;x<282;x++){
            if(x>=134 && x<cEdge)continue;
            if((x<18 || x>=264) && (row<9 || row>15))continue;
            if(x>=260 && x<264 && row<5)continue;
            if(x>=261 && x<264)continue;
            int pixel=getgfxproperty(sample,"pixel",x,row);
            int red=trunc((pixel & rm)*255.0/rm);
            int blue=trunc((pixel & bm)*255.0/bm);
            int green=trunc((pixel & gm)*255.0/gm);
            if(red>=76 && (red>blue+18 || green>155) && (row<16 || green>blue || green>155)){
                drawboxtoscreen(letters,x,row,1,1,pixel,0);
            }
        }
    }
    free(sample);
    setglobalvar("ui_gold_letters",letters);
    return letters;
}

// Add light only where the logo has colour. The black keyline stays dark.
void uiLogoLight(void logo, int top, int ms, int z)
{
    int center=ms*210/1000;
    if(center>485)return;
    void light=getglobalvar("ui_logo_light");
    if(light==NULL()){
        light=allocscreen(358,122);
        if(light==NULL())return;
        clearscreen(light);
        drawspritetoscreen(logo,light,0,0);
        setglobalvar("ui_logo_light",light);
    }
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"alpha",1);
    changedrawmethod(NULL(),"tintmode",2);
    int i;
    for(i=0;i<61;i++){
        int x=center+9-i;
        if(x<40 || x>444)continue;
        int line=top+i*2;
        changedrawmethod(NULL(),"clip",x-22,line,44,2);
        changedrawmethod(NULL(),"tintcolor",rgbcolor(52,57,70));
        drawscreen(light,64,top,z);
        changedrawmethod(NULL(),"clip",x-11,line,22,2);
        changedrawmethod(NULL(),"tintcolor",rgbcolor(100,109,130));
        drawscreen(light,64,top,z);
        changedrawmethod(NULL(),"clip",x-3,line,7,2);
        changedrawmethod(NULL(),"tintcolor",rgbcolor(240,250,255));
        drawscreen(light,64,top,z);
    }
    changedrawmethod(NULL(),"reset",1);

    // The red star is at (225,28) in the native 358 x 122 logo.
    int age=ms-1400;
    if(age < -180 || age>=500)return;
    int peak=age<0 ? 255+age*255/180 : 255-age*255/500;
    int power=peak*peak/255;
    int sx=289;
    int sy=top+28;
    for(i=1;i<=14;i++){
        int k=power*(15-i)/14;
        int radius=i*2;
        int glow=rgbcolor(k/8,k/16,k/28);
        drawbox(sx-i,sy-i/2,2*i+1,1+2*(i/2),z+1,glow,1);
        drawbox(sx-i/2,sy-i,1+2*(i/2),2*i+1,z+1,glow,1);
        drawbox(sx-radius,sy,2*radius+1,1,z+1,rgbcolor(k/3,k/4,k/5),1);
        drawbox(sx,sy-i-3,1,2*i+7,z+1,rgbcolor(k/4,k/5,k/6),1);
        if(i<9){
            int ray=rgbcolor(k/2,k/2,k/3);
            drawbox(sx-i,sy-i,1,1,z+1,ray,1);
            drawbox(sx+i,sy+i,1,1,z+1,ray,1);
            drawbox(sx-i,sy+i,1,1,z+1,ray,1);
            drawbox(sx+i,sy-i,1,1,z+1,ray,1);
        }
    }
    drawbox(sx-1,sy-1,3,3,z+1,rgbcolor(peak,peak,peak),1);
}


void uiTitleLogo(int y, int z)
{
    changedrawmethod(NULL(),"reset",1);
    void letters=uiGoldLetters();
    void sky=localizationCachedSprite("data/bgs/title/title1.png",NULL());
    if(letters==NULL() || sky==NULL())return;
    changedrawmethod(NULL(),"enabled",1);
    // Clear the previous outline under the lower bevel and the notch above the star.
    changedrawmethod(NULL(),"clip",82,y-26,293,64);
    drawsprite(sky,0,y-202,z);
    changedrawmethod(NULL(),"clip",278,y-114,34,17);
    drawsprite(sky,0,y-310,z);
    changedrawmethod(NULL(),"reset",1);
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"transbg",1);
    drawscreen(letters,98,y+3,z+1);
    changedrawmethod(NULL(),"reset",1);

    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"alpha",1);

    int ms=openborvariant("ticks")%4200;
    int pos=52+ms*175/1000;
    int i;
    if(pos<424){
        changedrawmethod(NULL(),"transbg",1);
        for(i=0;i<10;i++){
            int left=pos-i;
            if(left>84 && left<394){
                changedrawmethod(NULL(),"clip",left-13,y+3+i*2,26,2);
                drawscreen(letters,98,y+3,z+3);
                changedrawmethod(NULL(),"clip",left-3,y+3+i*2,7,2);
                drawscreen(letters,98,y+3,z+4);
            }
        }

    }
    changedrawmethod(NULL(),"reset",1);
    // Native-size indexed logo with a separate edge coverage mask.
    void logo=localizationCachedSprite("data/bgs/title/saint-hd.png","data/bgs/title/saint-hd-mask.png");
    if(logo!=NULL()){
        drawsprite(logo,64,y-118,z+5);
        uiLogoLight(logo,y-118,ms,z+6);
    }
}

// Screen-blended highlights on the painted stars, below the logo and prompts.
void uiSkyStar(int x,int y,int radius,int phase,int z)
{
    float pulse=0.5+0.5*sin(phase);
    int power=trunc(255*pulse*pulse*pulse);
    if(power<3)return;
    int i;
    for(i=1;i<=12;i++){
        int k=power*(13-i)/12;
        int r=1+i*radius/30;
        int h=r*2/3;
        int glow=rgbcolor(k/24,k/11,k/5);
        drawbox(x-r,y-h,2*r+1,2*h+1,z,glow,1);
        drawbox(x-h,y-r,2*h+1,2*r+1,z,glow,1);
        int ray=rgbcolor(k/4,k/2,k);
        int len=i*radius/12;
        drawbox(x-len,y,2*len+1,1,z,ray,1);
        drawbox(x,y-len,1,2*len+1,z,ray,1);
        if(i<=radius/3){
            int glint=rgbcolor(k/3,k/2,k);
            drawbox(x-i,y-i,1,1,z,glint,1);
            drawbox(x+i,y-i,1,1,z,glint,1);
            drawbox(x-i,y+i,1,1,z,glint,1);
            drawbox(x+i,y+i,1,1,z,glint,1);
        }
    }
}

void uiTitleStars(int z)
{
    int ms=openborvariant("ticks");
    uiSkyStar(66,28,40,(ms%2300)*360/2300+38,z);
    uiSkyStar(422,45,29,(ms%1940)*360/1940+176,z);
    uiSkyStar(452,87,24,(ms%2760)*360/2760+295,z);
    uiSkyStar(463,137,19,(ms%2180)*360/2180+78,z);
    uiSkyStar(442,228,27,(ms%2410)*360/2410+235,z);
    uiSkyStar(31,250,22,(ms%1820)*360/1820+120,z);
    uiSkyStar(69,271,17,(ms%2520)*360/2520+5,z);
    uiSkyStar(98,306,30,(ms%2090)*360/2090+260,z);
    uiSkyStar(342,384,19,(ms%1990)*360/1990+25,z);
}

int interfaceDraw()
{
    uiInit();
    uiPlayLocalizedOpening();
    if(!openborvariant("in_titlescreen") && getglobalvar("title_text_screen")!=NULL()){free(getglobalvar("title_text_screen"));setglobalvar("title_text_screen",NULL());}
    if(getglobalvar("ui_main_guide")){
        uiGuide();
        changedrawmethod(NULL(),"reset",1);
        // The native pause loop composites its frozen scene and queued UI together.
        if(openborvariant("in_level") && openborvariant("game_paused")==2)return 1;
        drawspriteq(openborvariant("vscreen"),0,openborconstant("MIN_INT"),openborconstant("MAX_INT"),0,0);
        clearspriteq();
        return 1;
    }
    if(openborvariant("in_titlescreen") && !openborvariant("in_level")){
        int frame=0;int i;
        for(i=0;i<openborvariant("ent_max");i++){
            void entity=getentity(i);
            if(entity!=NULL() && getentityproperty(entity,"exists") && getentityproperty(entity,"defaultname")=="bgtitle")frame=getentityproperty(entity,"animpos");
        }
        if(frame<0 || frame>19)frame=0;
        // Reuse the native animated artwork, so only the stock title prompt
        // changes language immediately, before native Tr reloads on menu entry.
        setdrawmethod(NULL(),0,256,256,0,0,0,0);
        uiSprite("data/bgs/title/title"+(frame+1)+".png",0,0,1000000200);
        uiTitleStars(1000000201);
        uiTitleLogo(138,1000000201);
        // Localized bitmap text: full Unicode glyph coverage, native placement.
        changedrawmethod(NULL(),"reset",1);
        if(openborvariant("elapsed_time")%200<100)uiText("title-prompt-v2",0,228,1000000202);
        uiText("title-language-flags",0,400,1000000202);
        changedrawmethod(NULL(),"reset",1);
    }
    return 0;
}

int uiRootHighlight(void screen,int x,int y,int rm,int gm,int bm)
{
    int pixel=getgfxproperty(screen,"pixel",x,y);
    if(pixel==0)return 0;
    float red=(pixel & rm)*1.0/rm;
    float green=(pixel & gm)*1.0/gm;
    float blue=(pixel & bm)*1.0/bm;
    return red>0.30 && green>0.24 && blue<green*0.65;
}

void uiSyncRootSelection(void screen)
{
    // Match the native cursor so the How To Play shortcut follows keyboard repeat.
    int row;int x;int y;int top;
    int rm=rgbcolor(255,0,0);int gm=rgbcolor(0,255,0);int bm=rgbcolor(0,0,255);
    int common=rm & gm & bm;rm=rm-common;gm=gm-common;bm=bm-common;
    setglobalvar("ui_menu",-1);
    if(rm==0 || gm==0 || bm==0)return;

    // Check known highlight pixels first. Scan the labels only when needed.
    for(row=0;row<5;row++){
        x=getglobalvar("ui_highlight_x_"+row);
        if(x!=NULL()){
            y=getglobalvar("ui_highlight_y_"+row);
            if(uiRootHighlight(screen,x,y,rm,gm,bm)){
                setglobalvar("ui_menu",row);
                return;
            }
        }
    }

    for(row=0;row<5;row++){
        top=261+row*11;
        for(y=top;y<top+11;y++)for(x=350;x<510;x++){
            if(uiRootHighlight(screen,x,y,rm,gm,bm)){
                setglobalvar("ui_highlight_x_"+row,x);
                setglobalvar("ui_highlight_y_"+row,y);
                setglobalvar("ui_menu",row);
                return;
            }
        }
    }
}

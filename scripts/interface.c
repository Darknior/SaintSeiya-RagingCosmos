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

    int subtitles=0;
    file=openfilestream("ragingcosmos-vf-subtitles.txt",1);
    if(file>=0){subtitles=getfilestreamargument(file,0,"int");closefilestream(file);}
    setglobalvar("ui_vf_subtitles",subtitles==1);
    setglobalvar("ui_lang",lang);setglobalvar("ui_confirmed",1);setglobalvar("ui_selector",0);
    setglobalvar("ui_menu",-1);setglobalvar("ui_view",0);setglobalvar("ui_ready",1);
    localizationExport();
}
void uiSave()
{
    int file=createfilestream();filestreamappend(file,getglobalvar("ui_lang"),2);
    savefilestream(file,"ragingcosmos-language.txt");closefilestream(file);localizationExport();
}
void uiRelease(){localizationRelease();if(getglobalvar("title_text_screen")!=NULL()){free(getglobalvar("title_text_screen"));setglobalvar("title_text_screen",NULL());}}
void uiSprite(void path,int x,int y,int layer){localizationSprite(path,x,y,layer);}
void uiText(void name,int x,int y,int layer){uiSprite("data/sprites/interface/"+locCode(getglobalvar("ui_lang"))+"/"+name+".png",x,y,layer);}
void uiClearKeys()
{
    setglobalvar("ui_key_moveleft",0);setglobalvar("ui_key_moveright",0);setglobalvar("ui_key_moveup",0);setglobalvar("ui_key_movedown",0);
    setglobalvar("ui_key_attack",0);setglobalvar("ui_key_start",0);setglobalvar("ui_key_jump",0);setglobalvar("ui_key_esc",0);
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
    if(direction!=previous || (released!=NULL() && now-released>=120)){
        setglobalvar("ui_repeat_dir_"+player,direction);
        setglobalvar("ui_repeat_at_"+player,now+475);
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

    int interval=150;
    if(!keys){
        changeplayerproperty(player,"newkeys",direction);
        // Keep a steady cadence and discard elapsed repeats after a slow frame.
        setglobalvar("ui_repeat_at_"+player,next+((now-next)/interval+1)*interval);
    }else if(keys & direction){
        setglobalvar("ui_repeat_at_"+player,now+interval);
    }
}

int uiCinemaOptionsOpen()
{
    return openborvariant("in_options") && !openborvariant("in_level") &&
           !openborvariant("in_video_options") && !openborvariant("in_sound_options") &&
           !openborvariant("in_control_options") && !openborvariant("in_system_options");
}

void uiToggleCinemaSubtitles()
{
    int enabled=getglobalvar("ui_vf_subtitles")!=1;
    setglobalvar("ui_vf_subtitles",enabled);
    int file=createfilestream();
    filestreamappend(file,enabled,2);
    savefilestream(file,"ragingcosmos-vf-subtitles.txt");
    closefilestream(file);
}

void uiDrawCinemaOptions()
{
    int enabled=getglobalvar("ui_vf_subtitles")==1;
    void label="Special: Leo French dub subtitles - OFF";
    if(enabled)label="Special: Leo French dub subtitles - ON";
    if(getglobalvar("ui_lang")==1){
        label="Special : sous-titres VF du Lion - NON";
        if(enabled)label="Special : sous-titres VF du Lion - OUI";
    }
    int x=(openborvariant("hresolution")-strwidth(label,5))/2;
    int y=openborvariant("vresolution")-48;
    setdrawmethod(NULL(),0,256,256,0,0,0,0);
    drawstring(x,y,5,label,1000000202);
}

void uiInput(int player)
{
    uiInit();
    uiRepeatMenuDirection(player);
    if(uiCinemaOptionsOpen() && playerkeys(player,1,"special")){
        if(player==0)uiToggleCinemaSubtitles();
        changeplayerproperty(player,"newkeys",0);
        return;
    }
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
            setglobalvar("ui_main_guide",1);setglobalvar("ui_view",2);setglobalvar("ui_page",0);setglobalvar("ui_clock",openborvariant("ticks"));uiClearKeys();changeplayerproperty(player,"newkeys",0);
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
int interfaceDraw()
{
    uiInit();
    if(uiCinemaOptionsOpen())uiDrawCinemaOptions();
    if(!openborvariant("in_titlescreen") && getglobalvar("title_text_screen")!=NULL()){free(getglobalvar("title_text_screen"));setglobalvar("title_text_screen",NULL());}
    if(getglobalvar("ui_main_guide")){
        uiGuide();
        changedrawmethod(NULL(),"reset",1);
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

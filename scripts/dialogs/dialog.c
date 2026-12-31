#import "data/scripts/native_localization_catalog.c"
#import "data/scripts/localization.c"
#import "data/scripts/library/dialog_positions.c"
#import "data/scripts/library/live_entity.c"

#import "data/scripts/library/dialog_panel.c"

#import "data/scripts/library/safe_expire.c"

// Only intro skips swap the cast under a blackout.
int bossIntro(void name)
{
    return name=="dialog_tremi1" || name=="dialog_jaki1" ||
           name=="dialog_marin1" || name=="dialog_shaina1" ||
           name=="dialog_aldebaran1" || name=="dialog_gemini1" ||
           name=="dialog_deathmask1" || name=="dialog_aiolia1" ||
           name=="dialog_shaka1" || name=="balance_dialog" ||
           name=="dialog_milo1" || name=="dialog_shura1" ||
           name=="dialog_camus1" || name=="dialog_aphrodite1" ||
           name=="dialog_great_pope1";
}

int bossEnding(void name)
{
    return name=="dialog_tremi_ending" || name=="dialog_shura2" ||
           name=="dialog_shura3" || name=="dialog_shura4" ||
           name=="dialog_camus2" || name=="dialog_camus3" ||
           name=="dialog_aphrodite2" || name=="dialog_great_pope4" ||
           name=="dialog_aldebaran2" || name=="dialog_aldebaran3" ||
           name=="dialog_gemini2" || name=="dialog_gemini3" ||
           name=="dialog_deathmask2" || name=="dialog_aiolia2" ||
           name=="dialog_aiolia3" || name=="dialog_aiolia4" ||
           name=="dialog_shaka2" || name=="dialog_shaka3" ||
           name=="dialog_shaka4" || name=="dialog_milo2" ||
           name=="dialog_milo3" || name=="dialog_milo4" ||
           name=="balance_dialog2";
}

void beginBossFight(void self, void name)
{
    int i;
    int count=openborvariant("ent_max");
    for(i=0;i<count;i++){
        void actor=getentity(i);
        if(actor==NULL() || !getentityproperty(actor,"exists"))continue;
        void model=getentityproperty(actor,"defaultname");
        // spawnScreen stores its stand-ins under their model names.
        if(getentityproperty(actor,"parent")==self && getentityvar(self,model)==actor){
            expireEntity(actor);
        }else if(name=="dialog_tremi1" && model=="tremi"){
            setentityvar(actor,"tremi_cape_removed",1);
        }else if(name=="dialog_great_pope1" && model=="great_pope"){
            setentityvar(actor,"skip_entrance",1);
        }
    }
    for(i=1;i<=4;i++)setglobalvar("line"+i,NULL());
    setglobalvar("portraitName",NULL());
    setglobalvar("portraitSide",NULL());
    setglobalvar("dialog_entity",NULL());
    setglobalvar("lockButton",0);
    dialogPositions(0);
    expireEntity(self);
}

void drawSkipButton(int degrees)
{
    int x=824;
    int y=447;
    int layer=1000000010;
    int dark=rgbcolor(9,14,34);
    int gold=rgbcolor(255,215,91);
    int rim=rgbcolor(110,132,165);
    int i;
    for(i=-19;i<=19;i++){
        int dx=19;
        while(dx*dx+i*i>380)dx--;
        drawbox(x-dx,y+i,2*dx+1,1,layer,dark,0);
        if(i>=-12 && i<=12){
            dx=12;
            while(dx*dx+i*i>156)dx--;
            drawbox(x-dx,y+i,2*dx+1,1,layer+1,rgbcolor(179-i*4,39,54),0);
        }
    }
    for(i=0;i<360;i+=3){
        int color=rim;
        if(i<degrees)color=gold;
        drawbox(x+trunc(16.5*sin(i))-1,y-trunc(16.5*cos(i))-1,3,3,layer+2,color,0);
    }
    drawstring(x-strwidth("B",0)/2,y-5,0,"B",layer+3);
    void label="SKIP";
    if(getglobalvar("ui_lang")==1)label="PASSER";
    drawstring(x-25-strwidth(label,0),y-5,0,label,layer+3);
}

int holdBossSkip(void self)
{
    void name=getentityproperty(self,"defaultname");
    int ending=bossEnding(name);
    if(!ending && !bossIntro(name))return 0;
    // Leave silent frames, fades, video playback and finishlevel to the timeline.
    if(ending){
        void line=getglobalvar("line1");
        if(line==NULL() || line=="")return 0;
        if(getentityvar(self,"skip_ending")==1){
            changeentityproperty(self,"nextanim",openborvariant("elapsed_time")+1);
            return 1;
        }
    }
    int now=openborvariant("elapsed_time");
    int duration=3*openborvariant("game_speed");
    int held=0;
    int i;
    for(i=0;i<openborvariant("maxplayers");i++){
        void key="skip_since_"+i;
        void startTick=getentityvar(self,key);
        // The intro can run before the first player entity exists.
        if(playerkeys(i,0,"jump")){
            if(startTick==NULL())setentityvar(self,key,now);
            else if(now-startTick>held)held=now-startTick;
        }else if(startTick!=NULL())setentityvar(self,key,NULL());
    }
    if(held>=duration){
        drawSkipButton(360);
        if(ending){
            setentityvar(self,"skip_ending",1);
            changeentityproperty(self,"nextanim",now+1);
        }else{
            // Hold the current pose until the outgoing scene is fully black.
            changeentityproperty(self,"nextanim",now+duration);
            setentityvar(self,"intro_fade_start",now);
            setglobalvar("intro_fade_out",now);
        }
        return 1;
    }
    drawSkipButton(held*360/duration);
    return 0;
}

void main()
{
    void self = getlocalvar("self");
    int textbox = getentityproperty(self, "type") == openborconstant("TYPE_TEXTBOX");
    if(textbox){
        // The script draws the entire box. Hide the old frame sprite.
        changedrawmethod(self, "enabled", 1);
        changedrawmethod(self, "scalex", 0);
        dialogPositions(getglobalvar("lockButton") == 1 && getentityvar(self, "keep_dialog_combatants") != 1);
    }

    if(dialoguePanelPaused())return;
    void fadeStart=getentityvar(self,"intro_fade_start");
    if(fadeStart!=NULL()){
        int now=openborvariant("elapsed_time");
        if(now-fadeStart>=openborvariant("game_speed")*2/5){
            setglobalvar("intro_fade_out",NULL());
            setglobalvar("intro_fade_in",now);
            beginBossFight(self,getentityproperty(self,"defaultname"));
        }
        return;
    }
    if(textbox && holdBossSkip(self))return;

    void a = getglobalvar("line1");
    void b = getglobalvar("line2");
    void c = getglobalvar("line3");
    void d = getglobalvar("line4");
    void portraitName = getglobalvar("portraitName");
    if(a == NULL() || a == "" || portraitName == NULL()){
        setentityvar(self, "dialog_paged_text", NULL());
        return;
    }

    void owner = getglobalvar("dialog_entity");
    if(owner != self){
        if(liveEntity(owner) != NULL())return;
        setglobalvar("dialog_entity", self);
    }

    if(b == NULL())b = "";
    if(c == NULL())c = "";
    if(d == NULL())d = "";
    int page = nativeDialogPage(a, b, c, d);
    void key = NULL();
    void frenchSprite = NULL();
    if(page >= 0){
        key = "dialog:" + page;
        frenchSprite = "dialog-" + page;
    }else{
        a = nativeText(a);
        b = nativeText(b);
        c = nativeText(c);
        d = nativeText(d);
    }
    void frenchPrefix = getentityvar(self, "dialog_fr_sprite_prefix");
    if(getglobalvar("ui_lang") == 1 && frenchPrefix != NULL()){
        frenchSprite = frenchPrefix + getentityproperty(self, "animpos");
    }
    drawDialoguePanel(key, portraitName, getglobalvar("portraitSide") == "left", 1, frenchSprite, a, b, c, d);
}

#import "data/scripts/native_localization_catalog.c"
#import "data/scripts/localization.c"
#import "data/scripts/library/dialog_positions.c"
#import "data/scripts/library/live_entity.c"

#import "data/scripts/library/dialog_panel.c"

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

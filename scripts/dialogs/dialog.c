#import "data/scripts/native_localization_catalog.c"
#import "data/scripts/localization.c"
#import "data/scripts/library/dialog_positions.c"
#import "data/scripts/library/live_entity.c"

#import "data/scripts/library/greek_frame.c"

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

    if(openborvariant("game_paused") == 2)return;
    // The native pause menu captures the current draw queue before setting game_paused.
    int player;
    for(player = 0; player < openborvariant("maxplayers"); player++){
        if(getplayerproperty(player, "entity") != NULL() && playerkeys(player, 1, "start"))return;
    }

    void a = getglobalvar("line1");
    void b = getglobalvar("line2");
    void c = getglobalvar("line3");
    void d = getglobalvar("line4");
    void portraitName = getglobalvar("portraitName");
    if(a == NULL() || a == "" || portraitName == NULL())return;

    void owner = getglobalvar("dialog_entity");
    if(owner != self){
        if(liveEntity(owner) != NULL())return;
        setentityvar(self, "dialog_input", 1);
        setglobalvar("dialog_entity", self);
    }

    if(b == NULL())b = "";
    if(c == NULL())c = "";
    if(d == NULL())d = "";
    int page = nativeDialogPage(a, b, c, d);
    int font = 5;
    int count = 4;
    void key = "dialog:" + page;
    if(page >= 0){
        count = localizedParagraphLines(key);
    }else{
        a = nativeText(a);
        b = nativeText(b);
        c = nativeText(c);
        d = nativeText(d);
        if(d == "")count = 3;
        if(c == "" && d == "")count = 2;
        if(b == "" && c == "" && d == "")count = 1;
    }

    int portrait = portraitName != "empty";
    int portraitOnLeft = getglobalvar("portraitSide") == "left";
    int width = 349;
    int height = count * 18 + 22;
    if(height < 102)height = 102;

    int x = (openborvariant("hresolution") - width) / 2;
    int y = 190;

    int textX = x + 12;
    int textY = y + (height - count * 18) / 2;
    int portraitX = x + width - 86;
    int layer = 1000000002;

    if(portrait && portraitOnLeft){
        portraitX = x + 12;
        textX = x + 94;
    }

    setdrawmethod(NULL(), 0, 256, 256, 0, 0, 0, 0);
    // Two half-opacity passes match the HUD background.
    drawbox(x, y, width, height, layer, rgbcolor(13, 19, 32), 6);
    drawbox(x, y, width, height, layer, rgbcolor(13, 19, 32), 6);
    drawGreekFrame(x, y, width, height, layer + 1);
    if(portrait){
        if(getglobalvar(portraitName) == NULL()){
            setglobalvar(portraitName, loadsprite("data/chars/dialogs/icons/" + portraitName + ".png"));
        }
        if(getglobalvar(portraitName) != NULL()){
            drawsprite(getglobalvar(portraitName), portraitX, y + (height - 76) / 2, layer + 2);
        }
    }

    if(page >= 0){
        localizedParagraph(key, textX, textY, layer + 3);
    }else{
        drawstring(textX, textY, font, a, layer + 3);
        drawstring(textX, textY + 18, font, b, layer + 3);
        drawstring(textX, textY + 36, font, c, layer + 3);
        drawstring(textX, textY + 54, font, d, layer + 3);
    }
}

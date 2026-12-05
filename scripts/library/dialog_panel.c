#ifndef RAGING_DIALOG_PANEL
#define RAGING_DIALOG_PANEL 1
#import "data/scripts/localization.c"
#import "data/scripts/library/greek_frame.c"

int dialoguePanelPaused()
{
    if(openborvariant("game_paused") == 2)return 1;
    // The pause menu captures the draw queue before setting game_paused.
    int player;
    for(player = 0; player < openborvariant("maxplayers"); player++){
        if(getplayerproperty(player, "entity") != NULL() && playerkeys(player, 1, "start"))return 1;
    }
    return 0;
}

void drawDialoguePortrait(void name, int x, int y, int layer)
{
    if(name == "empty")return;
    if(name == "mu_tutorial"){
        if(getglobalvar(name) == NULL()){
            setglobalvar(name, loadsprite("data/sprites/localization/mu-base/mu_dialog_combo.png"));
        }
        if(getglobalvar(name) == NULL())return;
        // The original tutorial artwork has the portrait at pixel (304, 17).
        changedrawmethod(NULL(), "enabled", 1);
        changedrawmethod(NULL(), "clip", x, y, 75, 75);
        drawsprite(getglobalvar(name), x - 304, y - 17, layer);
        changedrawmethod(NULL(), "clip", 0, 0, 0, 0);
        changedrawmethod(NULL(), "enabled", 0);
        return;
    }
    if(getglobalvar(name) == NULL()){
        setglobalvar(name, loadsprite("data/chars/dialogs/icons/" + name + ".png"));
    }
    if(getglobalvar(name) != NULL())drawsprite(getglobalvar(name), x, y, layer);
}

void drawDialoguePanel(void key, void portraitName, int portraitOnLeft,
                       void a, void b, void c, void d)
{
    int count = 4;
    if(key != NULL()){
        count = localizedParagraphLines(key);
    }else{
        if(d == "")count = 3;
        if(c == "" && d == "")count = 2;
        if(b == "" && c == "" && d == "")count = 1;
    }

    int width = 349;
    int height = count * 18 + 22;
    if(height < 102)height = 102;

    int x = (openborvariant("hresolution") - width) / 2;
    int y = 190;
    int textX = x + 12;
    int textY = y + (height - count * 18) / 2;
    int portraitX = x + width - 86;
    int layer = 1000000002;

    if(portraitName != "empty" && portraitOnLeft){
        portraitX = x + 12;
        textX = x + 94;
    }
    if(portraitName == "mu_tutorial"){
        // Preserve the tutorial catalogue's existing 258-pixel text lines.
        textX = x + 8;
        portraitX = x + width - 79;
    }

    setdrawmethod(NULL(), 0, 256, 256, 0, 0, 0, 0);
    int blue = rgbcolor(13, 19, 32);
    drawbox(x, y, width, height, layer, blue, 6);
    drawbox(x, y, width, height, layer, blue, 6);
    drawGreekFrame(x, y, width, height, layer + 1);
    drawDialoguePortrait(portraitName, portraitX, y + (height - 76) / 2, layer + 2);

    if(key != NULL()){
        localizedParagraph(key, textX, textY, layer + 3);
    }else{
        drawstring(textX, textY, 5, a, layer + 3);
        drawstring(textX, textY + 18, 5, b, layer + 3);
        drawstring(textX, textY + 36, 5, c, layer + 3);
        drawstring(textX, textY + 54, 5, d, layer + 3);
    }
}
#endif

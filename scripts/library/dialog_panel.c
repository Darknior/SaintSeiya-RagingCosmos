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

int dialoguePortraitOnLeft(void name, int authoredSide)
{
    if(strinfirst(name, "seiya") == name || strinfirst(name, "shiryu") == name ||
       strinfirst(name, "hyoga") == name || strinfirst(name, "shun") == name ||
       strinfirst(name, "ikki") == name)return 1;

    if(name == "mu_tutorial" || strinfirst(name, "aldebaran") == name ||
       strinfirst(name, "gemini") == name || strinfirst(name, "saga") == name ||
       strinfirst(name, "deathmask") == name || strinfirst(name, "aiolia") == name ||
       strinfirst(name, "shaka") == name || strinfirst(name, "milo") == name ||
       strinfirst(name, "shura") == name || strinfirst(name, "camus") == name ||
       strinfirst(name, "aphrodite") == name || strinfirst(name, "great_pope") == name)return 0;

    return authoredSide;
}

int dialoguePortraitSize(void name)
{
    if(name == "empty")return 0;
    // These icon families and the tutorial crop are 75 pixels square.
    if(name == "mu_tutorial" || name == "marin1" ||
       strinfirst(name, "athena") == name || strinfirst(name, "tremi") == name)return 75;
    return 77;
}

void dialoguePanelLine(void key, int line, void a, void b, void c, void d)
{
    if(key != NULL())return getglobalvar("loc_line_" + line);
    if(line == 0)return a;
    if(line == 1)return b;
    if(line == 2)return c;
    return d;
}

void drawDialoguePanel(void key, void portraitName, int portraitOnLeft, int timeline,
                       void frenchSprite,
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

    void self = getlocalvar("self");
    void paragraph = key;
    if(paragraph == NULL())paragraph = a + "|" + b + "|" + c + "|" + d;
    paragraph = portraitName + "|" + paragraph;
    int now = openborvariant("elapsed_time");
    int pageTime = openborvariant("game_speed");
    if(getentityvar(self, "dialog_test_fast") != 1)pageTime *= 5;
    int pages = (count + 2) / 3;
    if(getentityvar(self, "dialog_paged_text") != paragraph){
        setentityvar(self, "dialog_paged_text", paragraph);
        setentityvar(self, "dialog_paged_start", now);
        int duration = pages * pageTime;
        if(timeline > 0){
            changeentityproperty(self, "nextanim", now + duration);
        }else{
            // A negative timeline leaves the panel lifetime to its caller.
            if(timeline == 0)changeentityproperty(self, "lifespancountdown", duration);
            if(getglobalvar("mu_dialog_until") == NULL())setglobalvar("mu_dialog_until", now + duration);
            setentityvar(self, "dialog_paged_end", now + duration);
        }
    }
    int page = 0;
    if(pages > 1){
        page = (now - getentityvar(self, "dialog_paged_start")) / pageTime;
        if(page >= pages)page = pages - 1;
    }
    int firstLine = (page * count + pages - 1) / pages;
    int rows = ((page + 1) * count + pages - 1) / pages - firstLine;

    int portraitSize = dialoguePortraitSize(portraitName);
    int onLeft = dialoguePortraitOnLeft(portraitName, portraitOnLeft);
    int portraitPadding = 8;
    int textMargin = 20;
    // The frame adds 12 pixels on each side.
    int width = 346;
    int i;
    int lineSpacing = 18;
    int fontHeight = 13;
    int height = rows * lineSpacing + 22;
    if(height < 102)height = 102;

    int x = (openborvariant("hresolution") - width) / 2;
    int y = 190;
    // Route panels and the Taurus approach dialogue use the higher placement.
    int actorType = getentityproperty(self, "type");
    if(actorType == openborconstant("TYPE_PANEL") || actorType == openborconstant("TYPE_ENDLEVEL"))y = 132;
    int textY = y + (height - ((rows - 1) * lineSpacing + fontHeight)) / 2;
    int portraitX = x + portraitPadding;
    if(!onLeft)portraitX = x + width - portraitPadding - portraitSize;

    int textLeft = x + textMargin;
    int textRight = x + width - textMargin;
    if(portraitSize > 0){
        if(onLeft)textLeft = portraitX + portraitSize + textMargin;
        else textRight = portraitX - textMargin;
    }
    int textWidth = textRight - textLeft;
    int layer = 1000000002;

    setdrawmethod(NULL(), 0, 256, 256, 0, 0, 0, 0);
    int blue = rgbcolor(13, 19, 32);
    drawbox(x, y, width, height, layer, blue, 6);
    drawbox(x, y, width, height, layer, blue, 6);
    drawGreekFrame(x, y, width, height, layer + 1);
    drawDialoguePortrait(portraitName, portraitX, y + (height - portraitSize) / 2, layer + 2);

    if(getglobalvar("ui_lang") == 1 && frenchSprite != NULL()){
        void cacheKey = "dialog_fr_" + frenchSprite;
        void sprite = getglobalvar(cacheKey);
        if(sprite == NULL()){
            void path = "data/sprites/localization/fr-text/" + frenchSprite;
            sprite = loadsprite(path + ".png", path + "-mask.png");
            if(sprite != NULL())setglobalvar(cacheKey, sprite);
        }
        if(typeof(sprite) == openborconstant("VT_PTR")){
            changedrawmethod(NULL(), "enabled", 1);
            int clipHeight = y + height - textMargin - textY;
            if(clipHeight > rows * lineSpacing)clipHeight = rows * lineSpacing;
            changedrawmethod(NULL(), "clip", textLeft, textY, textWidth, clipHeight);
            drawsprite(sprite, textLeft, textY - firstLine * lineSpacing, layer + 3);
            changedrawmethod(NULL(), "clip", 0, 0, 0, 0);
            changedrawmethod(NULL(), "enabled", 0);
            return;
        }
    }

    int dialogueFont = 0;
    if(getglobalvar("ui_lang") >= 2)dialogueFont = 5;
    int widest = 0;
    for(i = 0; i < rows; i++){
        int advance = strwidth(dialoguePanelLine(key, firstLine + i, a, b, c, d),dialogueFont);
        if(advance > widest)widest = advance;
    }

    void canvas = NULL();
    if(widest > textWidth){
        canvas = getglobalvar("dialog_text_canvas");
        if(canvas == NULL()){
            canvas = allocscreen(openborvariant("hresolution"),3 * lineSpacing);
            setglobalvar("dialog_text_canvas",canvas);
        }
        clearscreen(canvas);
    }
    for(i = 0; i < rows; i++){
        void line = dialoguePanelLine(key, firstLine + i, a, b, c, d);
        if(line == "")continue;
        if(canvas != NULL())drawstringtoscreen(canvas,0,i * lineSpacing,dialogueFont,line);
        else drawstring(textLeft,textY + i * lineSpacing,dialogueFont,line,layer + 3);
    }
    if(canvas != NULL()){
        changedrawmethod(NULL(),"enabled",1);
        changedrawmethod(NULL(),"scalex",textWidth * 256 / widest);
        changedrawmethod(NULL(),"transbg",1);
        drawscreen(canvas,textLeft,textY,layer + 3);
        changedrawmethod(NULL(),"reset",1);
    }
}
#endif

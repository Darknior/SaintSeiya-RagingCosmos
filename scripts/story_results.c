#import "data/scripts/native_localization_catalog.c"
#import "data/scripts/localization.c"
#import "data/scripts/library/sanctuary_temple_light.c"
#import "data/scripts/library/sanctuary_stars.c"

void stageTimePair(int value)
{
    if(value < 10)return "0"+value;
    return ""+value;
}

void rememberStoryTemple()
{
    // Level-local simulation ticks stop during pause. Save before unloading.
    int hz = openborvariant("game_speed");
    int tick = openborvariant("elapsed_time");
    int seconds = tick / hz;
    int hundredths = (tick % hz) * 100 / hz;
    void duration = stageTimePair(seconds / 60)+":"+stageTimePair(seconds % 60)+"."+stageTimePair(hundredths);
    setglobalvar("story_clear_duration", duration);

    void path = get_level_property(NULL(), openborconstant("LEVEL_PROPERTY_NAME"));
    int temple;
    for(temple = 13; temple > 0; temple--){
        if(strinfirst(path, "data/levels/temple" + temple) == path)break;
    }
    void part = "";
    if(path=="data/levels/cosmos-trial.txt"){
        void branch=openborvariant("current_branch");
        int n;
        for(n=1;n<=6;n++){
            if(branch=="trial"+n || branch=="practice"+n)temple=n*2-1;
        }
        part="E";
    }else{
        void base="data/levels/temple"+temple;
        if(strinfirst(path,base+"-0-")==path)part="-0";
        if(strinfirst(path,base+"A-")==path)part="A";
        if(strinfirst(path,base+"B-")==path)part="B";
        if(strinfirst(path,base+"C-")==path)part="C";
    }
    setglobalvar("story_clear_part",part);
    setglobalvar("story_clear_temple", temple);
    int i;
    for(i = 0; i < 4; i++){
        void player = getplayerproperty(i, "entity");
        int health = 0;
        int maxHealth = 0;
        int cosmos = 0;
        int maxCosmos = 0;
        if(player != NULL() && getentityproperty(player, "exists")){
            health = getentityproperty(player, "health");
            maxHealth = getentityproperty(player, "maxhealth");
            cosmos = getentityproperty(player, "mp");
            maxCosmos = getentityproperty(player, "maxmp");
        }
        setglobalvar("story_clear_health"+i, health);
        setglobalvar("story_clear_max_health"+i, maxHealth);
        setglobalvar("story_clear_cosmos"+i, cosmos);
        setglobalvar("story_clear_max_cosmos"+i, maxCosmos);
    }
}

void storyClearTitle(int temple, int french)
{
    void part=getglobalvar("story_clear_part");
    if(part=="E")return "Test Your Might "+temple+"E";
    if(part=="-0" || part=="A" || part=="B" || part=="C")return french ? "Niveau "+temple+part+" termine" : "Stage "+temple+part+" Clear";
    if(temple == 0)return french ? "Prologue termine" : "Prologue Clear";
    if(temple == 13)return french ? "Palais du Grand Pope termine" : "Grand Pope's Palace Clear";
    void name = "";
    if(temple == 1)name = french ? "du Belier" : "Aries";
    if(temple == 2)name = french ? "du Taureau" : "Taurus";
    if(temple == 3)name = french ? "des Gemeaux" : "Gemini";
    if(temple == 4)name = french ? "du Cancer" : "Cancer";
    if(temple == 5)name = french ? "du Lion" : "Leo";
    if(temple == 6)name = french ? "de la Vierge" : "Virgo";
    if(temple == 7)name = french ? "de la Balance" : "Libra";
    if(temple == 8)name = french ? "du Scorpion" : "Scorpio";
    if(temple == 9)name = french ? "du Sagittaire" : "Sagittarius";
    if(temple == 10)name = french ? "du Capricorne" : "Capricorn";
    if(temple == 11)name = french ? "du Verseau" : "Aquarius";
    if(temple == 12)name = french ? "des Poissons" : "Pisces";
    return french ? "Temple " + name + " termine" : name + " Temple Clear";
}

void storyClearCentered(int x, int y, int font, void label, int layer)
{
    drawstring(x - strwidth(label, font) / 2, y, font, label, layer);
}

void drawStoryClearTitle(int center, int y, int temple, int french, int layer)
{
    int font = 7;
    void title = storyClearTitle(temple, french);
    int left = center - strwidth(title, font) / 2;
    drawstring(left, y, font, title, layer);
    if(!french || getglobalvar("story_clear_part")=="E")return;

    // The pixel font has no accented glyphs. Draw the acute accents above its e's.
    int color = rgbcolor(236, 237, 248);
    int accent = left + strwidth(title, font) - strwidth("e", font) / 2;
    drawbox(accent, y-2, 2, 1, layer+1, color, 0);
    drawbox(accent+1, y-3, 2, 1, layer+1, color, 0);
    if((temple == 1 || temple == 3) && getglobalvar("story_clear_part")==""){
        void prefix = temple == 1 ? "Temple du B" : "Temple des G";
        accent = left + strwidth(prefix, font) + strwidth("e", font) / 2;
        drawbox(accent, y-2, 2, 1, layer+1, color, 0);
        drawbox(accent+1, y-3, 2, 1, layer+1, color, 0);
    }
}

void drawStoryScoreBorder(int x, int y, int w, int h, int layer)
{
    int silver = rgbcolor(167, 193, 231);
    int steel = rgbcolor(66, 94, 151);
    int gold = rgbcolor(218, 172, 92);
    drawbox(x+8, y, w-16, 1, layer, silver, 0);
    drawbox(x+8, y+h-1, w-16, 1, layer, silver, 0);
    drawbox(x, y+8, 1, h-16, layer, steel, 0);
    drawbox(x+w-1, y+8, 1, h-16, layer, steel, 0);
    int i;
    for(i=0; i<4; i++){
        int cornerX = x+4+(i%2)*(w-9);
        int cornerY = y+4+(i/2)*(h-9);
        int dy;
        for(dy=-4; dy<=4; dy++){
            int length=4-dy;
            if(dy<0)length=4+dy;
            drawbox(cornerX-length, cornerY+dy, 2*length+1, 1, layer+1, steel, 0);
        }
        drawbox(cornerX-2, cornerY, 5, 1, layer+2, gold, 0);
        drawbox(cornerX, cornerY-2, 1, 5, layer+2, gold, 0);
    }
}

void drawStoryScoreGauge(int x, int y, int value, int maximum, int color, int layer)
{
    int width=67;
    drawbox(x, y, width, 5, layer, rgbcolor(64, 83, 121), 0);
    drawbox(x+1, y+1, width-2, 3, layer+1, rgbcolor(5, 10, 25), 0);
    if(value>0 && maximum>0){
        int fill=(width-2)*value/maximum;
        if(fill<1)fill=1;
        if(fill>width-2)fill=width-2;
        drawbox(x+1, y+1, fill, 3, layer+2, color, 0);
    }
}

void drawStoryScorePortrait(void name, int health, int maxHealth, int x, int y, int layer)
{
    void icon="icon1";
    if(maxHealth>0 && health*2<maxHealth)icon="icon-injured";
    if(maxHealth>0 && health*5<maxHealth)icon="icon-critical";
    void sprite=localizationCachedSprite("data/chars/"+name+"/palettes/"+icon+".png", NULL());
    if(sprite==NULL() && icon!="icon1"){
        sprite=localizationCachedSprite("data/chars/"+name+"/palettes/icon1.png", NULL());
    }
    if(sprite!=NULL()){
        changedrawmethod(NULL(), "enabled", 1);
        changedrawmethod(NULL(), "scalex", 208);
        changedrawmethod(NULL(), "scaley", 208);
        drawsprite(sprite, x, y, layer);
        changedrawmethod(NULL(), "reset", 1);
    }
}

void drawStoryResultsStars(int x, int y, int layer)
{
    int time=openborvariant("ticks");
    drawSanctuaryStar(x+39, y+26, time, 2700, 610, layer);
    drawSanctuaryStar(x+85, y+23, time, 3100, 950, layer);
    drawSanctuaryStar(x+143, y+34, time, 4100, 2020, layer);
    drawSanctuaryStar(x+110, y+53, time, 3300, 1620, layer);
    drawSanctuaryStar(x+158, y+56, time, 4600, 3150, layer);
    drawSanctuaryStar(x+70, y+75, time, 3500, 1180, layer);
    drawSanctuaryStar(x+271, y+22, time, 3750, 330, layer);
    drawSanctuaryStar(x+359, y+28, time, 4400, 1550, layer);
    drawSanctuaryStar(x+467, y+18, time, 3600, 2900, layer);
    drawSanctuaryStar(x+554, y+24, time, 3900, 2660, layer);
    drawSanctuaryStar(x+647, y+18, time, 3200, 2280, layer);
    drawSanctuaryStar(x+721, y+48, time, 3100, 1250, layer);
    drawSanctuaryStar(x+763, y+35, time, 2900, 470, layer);
    drawSanctuaryStar(x+812, y+51, time, 4650, 3850, layer);
    drawSanctuaryStar(x+691, y+108, time, 4200, 1940, layer);
    drawSanctuaryStar(x+762, y+93, time, 4300, 730, layer);
    drawSanctuaryStar(x+813, y+106, time, 3650, 2800, layer);
    drawSanctuaryStar(x+640, y+100, time, 4700, 960, layer);
    drawSanctuaryStar(x+572, y+94, time, 3850, 1750, layer);
    drawSanctuaryStar(x+502, y+98, time, 4450, 720, layer);
    drawSanctuaryStar(x+362, y+91, time, 4050, 3380, layer);
}

int drawStoryResults()
{
    if(!openborvariant("in_showcomplete")){
        setglobalvar("story_clear_music_started", NULL());
        return 0;
    }
    if(!getglobalvar("story_clear_music_started")){
        // Use the music stream here. The pause map uses a PCM copy so it can
        // resume its stage music at the same position.
        playmusic("data/music/prologue", 1, 0);
        setglobalvar("story_clear_music_started", 1);
    }

    int w = openborvariant("hresolution");
    int h = openborvariant("vresolution");
    int originX = (w-864)/2;
    int originY = (h-486)/2;
    int x = originX+505;
    int y = originY+132;
    int layer = 1000000000;
    int french = getglobalvar("ui_lang") == 1;
    int temple = getglobalvar("story_clear_temple");
    int i;

    drawbox(0, 0, w, h, layer, rgbcolor(5, 10, 32), 0);
    changedrawmethod(NULL(), "reset", 1);
    // The complete night map has a continuous sky and terrain. Mirror its
    // far-right edge to fill the margin beyond the mountains.
    void landscape = "data/bgs/sanctuary-map/map.png";
    int landscapeX = originX-166;
    localizationSprite(landscape, landscapeX, originY, layer+1);
    changedrawmethod(NULL(), "enabled", 1);
    changedrawmethod(NULL(), "flipx", 1);
    localizationSprite(landscape, landscapeX+1728, originY, layer+1);
    changedrawmethod(NULL(), "reset", 1);

    drawStoryResultsStars(originX, originY, layer+2);
    drawSanctuaryTempleLight(temple, landscapeX+168, originY+33, layer+3);

    int blue = rgbcolor(15, 28, 62);
    int gold = rgbcolor(188, 151, 87);
    int dark = rgbcolor(7, 15, 38);
    drawStoryScoreBorder(originX+15, originY+15, 834, 456, layer+4);

    drawbox(originX+169, originY+35, 526, 45, layer+7, dark, 0);
    drawStoryScoreBorder(originX+169, originY+35, 526, 45, layer+8);
    drawbox(originX+181, originY+75, 502, 1, layer+12, gold, 0);
    drawStoryClearTitle(w/2, originY+49, temple, french, layer+13);

    drawbox(x, y-39, 317, 35, layer+7, dark, 0);
    drawStoryScoreBorder(x, y-39, 317, 35, layer+8);
    drawstring(x+22, y-26, 0, french ? "TEMPS" : "TIME", layer+13);
    drawbox(x+105, y-31, 1, 19, layer+12, gold, 0);
    void duration = getglobalvar("story_clear_duration");
    storyClearCentered(x+211, y-30, 7, duration, layer+13);
    // Font 7 has no colon. Align two dots to the fixed seconds suffix.
    int dots = x+211+(strwidth(duration,7)+1)/2-strwidth("00.00",7)-5;
    drawbox(dots, y-27, 3, 3, layer+14, rgbcolor(255,255,255), 0);
    drawbox(dots, y-20, 3, 3, layer+14, rgbcolor(255,255,255), 0);

    drawbox(x, y, 317, 315, layer+7, dark, 0);
    drawStoryScoreBorder(x, y, 317, 315, layer+8);
    drawbox(x+12, y+14, 293, 31, layer+12, blue, 0);
    drawbox(x+12, y+45, 293, 1, layer+12, gold, 0);

    drawstring(x+22, y+24, 0, french ? "CHEVALIER" : "SAINT", layer+13);
    storyClearCentered(x+161, y+24, 0, "SCORE", layer+13);
    storyClearCentered(x+211, y+24, 0, french ? "VIES" : "LIVES", layer+13);
    storyClearCentered(x+267, y+24, 0, "CREDITS", layer+13);

    int row = 0;
    for(i = 0; i < 4; i++){
        void name = getplayerproperty(i, "name");
        int lives = getplayerproperty(i, "lives");
        int score = getplayerproperty(i, "score");
        if(name != NULL() && name != "" && (getplayerproperty(i, "hasplayed") || lives > 0 || score > 0)){
            int top = y+52+row*57;
            drawbox(x+12, top, 293, 53, layer+12, blue, 0);
            drawbox(x+12, top+52, 293, 1, layer+12, rgbcolor(55, 75, 123), 0);
            int health=getglobalvar("story_clear_health"+i);
            int maxHealth=getglobalvar("story_clear_max_health"+i);
            int cosmos=getglobalvar("story_clear_cosmos"+i);
            int maxCosmos=getglobalvar("story_clear_max_cosmos"+i);
            drawStoryScorePortrait(name, health, maxHealth, x+17, top+7, layer+13);
            drawstring(x+60, top+6, 0, "P"+(i+1)+"  "+nativeDisplayName(name), layer+13);
            drawstring(x+60, top+25, 0, french ? "Vie" : "HP", layer+13);
            drawStoryScoreGauge(x+119, top+28, health, maxHealth, rgbcolor(247, 171, 69), layer+13);
            drawstring(x+60, top+38, 0, "Cosmos", layer+13);
            drawStoryScoreGauge(x+119, top+41, cosmos, maxCosmos, rgbcolor(94, 198, 250), layer+13);
            storyClearCentered(x+161, top+6, 0, ""+score, layer+13);
            storyClearCentered(x+211, top+6, 0, ""+lives, layer+13);
            storyClearCentered(x+267, top+6, 0, ""+getplayerproperty(i, "credits"), layer+13);
            row++;
        }
    }
    storyClearCentered(x+158, y+287, 0, french ? "START  /  CONTINUER" : "START  /  CONTINUE", layer+13);
    return 1;
}

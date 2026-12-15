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
    if(font == 4 && getglobalvar("ui_lang") == 1 &&
       strinfirst(text, "HEALTH + ") == text){
        // Use the green glyph sheet as a masked sprite for accented bonuses.
        void amount = strright(text, 9);
        void path = "data/sprites/localization/fr-text/bonus-energy-" + amount;
        void label = localizationCachedSprite(path + ".png",path + "-mask.png");
        if(label != NULL()){
            int width = getgfxproperty(label, "width");
            drawsprite(label,x-xPos-width/2,z-y-yPos,z);
            return;
        }
    }
	text=nativeText(text);
	drawstring(x-xPos-(strwidth(text, font)/2), z-y-yPos, font, text, z);
}
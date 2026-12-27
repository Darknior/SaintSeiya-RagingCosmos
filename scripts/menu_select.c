#import "data/scripts/library/live_entity.c"
#import "data/scripts/native_localization_catalog.c"
#import "data/scripts/library/safe_expire.c"
void main()
{
	void self = getlocalvar("self");
	
	if(openborvariant("in_selectscreen")){
		if(openborvariant("current_set") <= 2 || openborvariant("current_set") == 44){
            int clock = 0;
            if(getglobalvar("ss_cursor_clock") != NULL()){clock = getglobalvar("ss_cursor_clock");}
            setglobalvar("ss_cursor_clock", (clock + 1) % 96);
            drawBlueSelectionFrames(self);
            drawStory();
        }
	}
	
	if(!openborvariant("in_selectscreen")){expireEntity(self);}

}

void drawBlueSelectionStrip(void sprite, int dx, int dy,
                            int left, int top, int right, int bottom)
{
    changedrawmethod(NULL(), "clip", left + dx, top + dy, right - left, bottom - top);
    drawsprite(sprite, dx, dy, -1999);
}

void drawBlueSelectionFrames(void self)
{
    void sprite = getentityproperty(self, "sprite");
    if(sprite == NULL())return;

    // Reuse the animated sky inside 2P, keeping each slot's gold trim and badge.
    changedrawmethod(NULL(), "reset", 1);
    changedrawmethod(NULL(), "enabled", 1);
    int slot;
    for(slot = 0; slot < 4; slot++){
        if(slot == 1)continue;
        int dx = 0;
        int dy = 0;
        if(slot >= 2)dx = 648;
        if(!(slot % 2))dy = -208;

        drawBlueSelectionStrip(sprite, dx, dy, 58, 256, 80, 259);
        drawBlueSelectionStrip(sprite, dx, dy, 143, 256, 160, 259);
        drawBlueSelectionStrip(sprite, dx, dy, 52, 259, 84, 264);
        drawBlueSelectionStrip(sprite, dx, dy, 136, 259, 165, 264);
        drawBlueSelectionStrip(sprite, dx, dy, 46, 264, 94, 268);
        drawBlueSelectionStrip(sprite, dx, dy, 126, 264, 170, 268);
        drawBlueSelectionStrip(sprite, dx, dy, 44, 268, 104, 272);
        drawBlueSelectionStrip(sprite, dx, dy, 116, 268, 175, 272);
        drawBlueSelectionStrip(sprite, dx, dy, 41, 272, 177, 276);
        drawBlueSelectionStrip(sprite, dx, dy, 38, 276, 179, 392);
        drawBlueSelectionStrip(sprite, dx, dy, 39, 392, 177, 398);
        drawBlueSelectionStrip(sprite, dx, dy, 43, 398, 173, 404);
        drawBlueSelectionStrip(sprite, dx, dy, 47, 404, 169, 411);
        drawBlueSelectionStrip(sprite, dx, dy, 51, 411, 165, 419);
        drawBlueSelectionStrip(sprite, dx, dy, 54, 419, 102, 423);
        drawBlueSelectionStrip(sprite, dx, dy, 116, 419, 160, 423);
        drawBlueSelectionStrip(sprite, dx, dy, 60, 423, 99, 427);
        drawBlueSelectionStrip(sprite, dx, dy, 119, 423, 155, 427);
    }
    changedrawmethod(NULL(), "reset", 1);
}

void drawStory()
{//Draw characters attributes in select screen
 //Thanks to msmalik681!!!
	void vName1	= getplayerproperty(0, "name");
	void vName2	= getplayerproperty(1, "name");
	void vName3	= getplayerproperty(2, "name");
	void vName4	= getplayerproperty(3, "name");
	
	//CHARACTERS INFO
	if(vName1){
		if(getglobalvar("previewModel0") == NULL()){setglobalvar("previewModel0", vName1);} //USED TO GET THE PREVIEW MODEL BY THE FIRST TIME
		storyInfo(getglobalvar("previewModel0"), 0);
	}
	if(vName2){
		if(getglobalvar("previewModel1") == NULL()){setglobalvar("previewModel1", vName2);} //USED TO GET THE PREVIEW MODEL BY THE FIRST TIME
		storyInfo(getglobalvar("previewModel1"), 1);
	}
	if(vName3){
		if(getglobalvar("previewModel2") == NULL()){setglobalvar("previewModel2", vName3);} //USED TO GET THE PREVIEW MODEL BY THE FIRST TIME
		storyInfo(getglobalvar("previewModel2"), 2);
	}
	if(vName4){
		if(getglobalvar("previewModel3") == NULL()){setglobalvar("previewModel3", vName4);} //USED TO GET THE PREVIEW MODEL BY THE FIRST TIME
		storyInfo(getglobalvar("previewModel3"), 3);
	}
}

void placeSelectionPreview(void preview, int slot, void hero)
{
    int x = 106;
    int y = 146;
    if(slot >= 2)x = 757;
    if(slot % 2)y = 355;

    // Center the idle silhouette, then match the victory feet to it.
    int victory = getentityproperty(preview, "animationID") == openborconstant("ANI_VICTORY");
    int dx = 0;
    int dy = 56;
    if(hero == "seiya"){
        dx = -1; dy = 54;
        if(victory){dx = 18; dy = 48;}
    }else if(hero == "shiryu"){
        dx = -5; dy = 59;
        if(victory){dx = 1; dy = 58;}
    }else if(hero == "hyoga"){
        dx = 0; dy = 55;
        if(victory){dx = -6; dy = 56;}
    }else if(hero == "shun"){
        dx = -7; dy = 51;
        if(victory)dy = 55;
    }else if(hero == "ikki"){
        dx = -1; dy = 62;
        if(victory)dx = 0;
    }
    if(slot >= 2)dx = -dx;
    x += dx;
    y += dy;
    changeentityproperty(preview, "position", x, y, 0);
}

void flashConfirmedPreview(void preview, int start)
{
    int now = openborvariant("ticks");
    if(start){
        setentityvar(preview, "selection_flash_until", now + 110);
        setentityvar(preview, "selection_flash_draw_enabled", getdrawmethod(preview, "enabled"));
        changedrawmethod(preview, "enabled", 1);
        changedrawmethod(preview, "fillcolor", rgbcolor(255, 255, 255));
        return;
    }
    void until = getentityvar(preview, "selection_flash_until");
    if(until == NULL() || now < until)return;
    changedrawmethod(preview, "fillcolor", 0);
    changedrawmethod(preview, "enabled", getentityvar(preview, "selection_flash_draw_enabled"));
    setentityvar(preview, "selection_flash_until", NULL());
    setentityvar(preview, "selection_flash_draw_enabled", NULL());
}

void playSelectionVictorySound(void hero)
{
    void filename = "select-victory.wav";
    int sample = loadsample("data/chars/" + hero + "/sounds/" + filename);
    if(sample >= 0){
        int volume = openborvariant("effectvol");
        playsample(sample, 0, volume, volume, 100, 0);
    }
}

void storyInfo(void vName, int pIndex)
{//Script used to reduce code size

	if(vName){
		
		//GLOBAL USAGE
		void self	= getlocalvar("self");
		void cursor;

		void previewEntity=liveEntity(getglobalvar("previewEntity"+pIndex));
        if(previewEntity!=NULL()){
            if(getentityvar(previewEntity,"selection_preview")!=pIndex+1)previewEntity=NULL();
        }
        if(previewEntity==NULL())setglobalvar("previewEntity"+pIndex,NULL());
		int xCol	= 719;	//X DIFERRENCE BETWEEN PLAYERS COLUMNS
		int yLine	= 182;	//X DIFERRENCE BETWEEN PLAYERS LINES
		int aniDif	= 4;	//DIFFERENCE BETWEEN "FOLLOW" ANIMATIONS (EX: FOLLOW1, FOLLOW2, FOLLOW3, ETC...)

		//GET THE CURRENT ANIMATION OF THE HIGHLIGHTED/SELECTED CHARACTER
        void nativePreview = liveEntity(getglobalvar("defaultEntity"+pIndex));
		int pNumber		= pIndex+1;

		//CALCULATE LINES AND COLUMNS FOR MODEL PREVIEW POSITION
		int xPrev	= 40;	//X VALUE USED TO ADJUST PREVIEW MODEL IN SELECT SCREEN
		int yPrev	= 200;	//Y VALUE USED TO ADJUST PREVIEW MODEL IN SELECT SCREEN
		int facing	= 1;

		if(pNumber == 2){yPrev = yPrev+yLine;}
		if(pNumber == 3){xPrev = xPrev+xCol+facing;facing = 0;}
		if(pNumber == 4){xPrev = xPrev+xCol+facing;yPrev = yPrev+yLine;facing = 0;}

		//SPAWN MODEL PREVIEW BY THE FIRST TIME
		if(getglobalvar("previewEntity"+pIndex) == NULL()){
			clearspawnentry();
			setspawnentry("name", vName);
			previewEntity = spawn();
            if(previewEntity==NULL())return;
			changeentityproperty(previewEntity, "type", openborconstant("TYPE_NPC"));
			changeentityproperty(previewEntity, "position", xPrev, yPrev, 0);
			changeentityproperty(previewEntity, "direction", facing);
			changeentityproperty(previewEntity, "animation", openborconstant("ANI_IDLE"));
			changeentityproperty(previewEntity, "map", 0);
			setentityvar(previewEntity, "selection_preview", pIndex+1);
			setglobalvar("previewEntity"+pIndex, previewEntity);
		}

        placeSelectionPreview(previewEntity, pIndex, vName);
        flashConfirmedPreview(previewEntity, 0);

		//SPAWN CURSOR BY THE FIRST TIME
		if(getlocalvar("cursor"+pNumber) == NULL()){
			clearspawnentry();
			setspawnentry("name", "cursor_a");
			cursor = spawn();
			changeentityproperty(cursor, "position", 0, 0, 0);
			changeentityproperty(cursor, "direction", 1);
			changeentityproperty(cursor, "animation", openborconstant("ANI_FOLLOW"+pNumber));
			setlocalvar("cursor"+pNumber, cursor);
		}
		
		//CHANGE CURSOR POSITION ACCORDING TO THE HERO'S NAME
		// Exact portrait origins (top left).

		if(getlocalvar("cursor"+pNumber) != NULL()){
			if(vName == "seiya"){	changeentityproperty(getlocalvar("cursor"+pNumber), "position", 354, 318, 0);}
			if(vName == "shiryu"){	changeentityproperty(getlocalvar("cursor"+pNumber), "position", 275, 193, 0);}
			if(vName == "hyoga"){	changeentityproperty(getlocalvar("cursor"+pNumber), "position", 434, 193, 0);}
			if(vName == "shun"){	changeentityproperty(getlocalvar("cursor"+pNumber), "position", 196, 318, 0);}
			if(vName == "ikki"){	changeentityproperty(getlocalvar("cursor"+pNumber), "position", 513, 318, 0);}
		}

        int nameCenterX = 106;
        int nameY = 64;
        if(pIndex >= 2)nameCenterX = 757;
        if(pIndex % 2)nameY = 273;
        int nameFont = 1;
        void label = nativeDisplayName(vName);
        drawstring(nameCenterX - strwidth(label, nameFont) / 2, nameY, nameFont, label);

        if(nativePreview == NULL() ||
           getentityproperty(nativePreview, "animationID") != openborconstant("ANI_PICK")){
            drawCursorPulse(vName, pNumber);
            return;
        }

        int state = getentityvar(previewEntity, "selection_confirmed");
        if(!state){
            void selectedCursor = getlocalvar("cursor"+pNumber);
            if(selectedCursor != NULL()){
                changeentityproperty(selectedCursor, "animation", openborconstant("ANI_FOLLOW"+(pNumber+aniDif)));
            }
            changeplayerproperty(pIndex, "name", vName);
            setentityvar(previewEntity, "selection_confirmed", 1);
            changeentityproperty(previewEntity, "animation", openborconstant("ANI_VICTORY"));
            placeSelectionPreview(previewEntity, pIndex, vName);
            flashConfirmedPreview(previewEntity, 1);
            playSelectionVictorySound(vName);
        }else if(state == 2){
            return;
        }else if(!getentityproperty(previewEntity, "animating")){
            changeentityproperty(nativePreview, "aiflag", "animating", 0);
            setentityvar(previewEntity, "selection_confirmed", 2);
            return;
        }

        // Hold the native confirmation while the visible victory finishes.
        int now = openborvariant("elapsed_time");
        changeentityproperty(nativePreview, "nextanim", now + 100);
	}
}

void drawCursorPulse(void hero, int player)
{
    int x = 0;
    int y = 0;
    int frame = getglobalvar("ss_cursor_clock") / 8;
    void sprite;
    void key = "ss_cursor_sprite_"+player+"_"+frame;
    if(hero == "seiya"){x=354;y=318;}
    else if(hero == "shiryu"){x=275;y=193;}
    else if(hero == "hyoga"){x=434;y=193;}
    else if(hero == "shun"){x=196;y=318;}
    else if(hero == "ikki"){x=513;y=318;}
    else{return;}
    sprite = getglobalvar(key);
    if(sprite == NULL()){
        if(player == 1 && frame == 0){sprite = loadsprite("data/bgs/select/cursor01_pulse00.png");}
        if(player == 1 && frame == 1){sprite = loadsprite("data/bgs/select/cursor01_pulse01.png");}
        if(player == 1 && frame == 2){sprite = loadsprite("data/bgs/select/cursor01_pulse02.png");}
        if(player == 1 && frame == 3){sprite = loadsprite("data/bgs/select/cursor01_pulse03.png");}
        if(player == 1 && frame == 4){sprite = loadsprite("data/bgs/select/cursor01_pulse04.png");}
        if(player == 1 && frame == 5){sprite = loadsprite("data/bgs/select/cursor01_pulse05.png");}
        if(player == 1 && frame == 6){sprite = loadsprite("data/bgs/select/cursor01_pulse06.png");}
        if(player == 1 && frame == 7){sprite = loadsprite("data/bgs/select/cursor01_pulse07.png");}
        if(player == 1 && frame == 8){sprite = loadsprite("data/bgs/select/cursor01_pulse08.png");}
        if(player == 1 && frame == 9){sprite = loadsprite("data/bgs/select/cursor01_pulse09.png");}
        if(player == 1 && frame == 10){sprite = loadsprite("data/bgs/select/cursor01_pulse10.png");}
        if(player == 1 && frame == 11){sprite = loadsprite("data/bgs/select/cursor01_pulse11.png");}
        if(player == 2 && frame == 0){sprite = loadsprite("data/bgs/select/cursor02_pulse00.png");}
        if(player == 2 && frame == 1){sprite = loadsprite("data/bgs/select/cursor02_pulse01.png");}
        if(player == 2 && frame == 2){sprite = loadsprite("data/bgs/select/cursor02_pulse02.png");}
        if(player == 2 && frame == 3){sprite = loadsprite("data/bgs/select/cursor02_pulse03.png");}
        if(player == 2 && frame == 4){sprite = loadsprite("data/bgs/select/cursor02_pulse04.png");}
        if(player == 2 && frame == 5){sprite = loadsprite("data/bgs/select/cursor02_pulse05.png");}
        if(player == 2 && frame == 6){sprite = loadsprite("data/bgs/select/cursor02_pulse06.png");}
        if(player == 2 && frame == 7){sprite = loadsprite("data/bgs/select/cursor02_pulse07.png");}
        if(player == 2 && frame == 8){sprite = loadsprite("data/bgs/select/cursor02_pulse08.png");}
        if(player == 2 && frame == 9){sprite = loadsprite("data/bgs/select/cursor02_pulse09.png");}
        if(player == 2 && frame == 10){sprite = loadsprite("data/bgs/select/cursor02_pulse10.png");}
        if(player == 2 && frame == 11){sprite = loadsprite("data/bgs/select/cursor02_pulse11.png");}
        if(player == 3 && frame == 0){sprite = loadsprite("data/bgs/select/cursor03_pulse00.png");}
        if(player == 3 && frame == 1){sprite = loadsprite("data/bgs/select/cursor03_pulse01.png");}
        if(player == 3 && frame == 2){sprite = loadsprite("data/bgs/select/cursor03_pulse02.png");}
        if(player == 3 && frame == 3){sprite = loadsprite("data/bgs/select/cursor03_pulse03.png");}
        if(player == 3 && frame == 4){sprite = loadsprite("data/bgs/select/cursor03_pulse04.png");}
        if(player == 3 && frame == 5){sprite = loadsprite("data/bgs/select/cursor03_pulse05.png");}
        if(player == 3 && frame == 6){sprite = loadsprite("data/bgs/select/cursor03_pulse06.png");}
        if(player == 3 && frame == 7){sprite = loadsprite("data/bgs/select/cursor03_pulse07.png");}
        if(player == 3 && frame == 8){sprite = loadsprite("data/bgs/select/cursor03_pulse08.png");}
        if(player == 3 && frame == 9){sprite = loadsprite("data/bgs/select/cursor03_pulse09.png");}
        if(player == 3 && frame == 10){sprite = loadsprite("data/bgs/select/cursor03_pulse10.png");}
        if(player == 3 && frame == 11){sprite = loadsprite("data/bgs/select/cursor03_pulse11.png");}
        if(player == 4 && frame == 0){sprite = loadsprite("data/bgs/select/cursor04_pulse00.png");}
        if(player == 4 && frame == 1){sprite = loadsprite("data/bgs/select/cursor04_pulse01.png");}
        if(player == 4 && frame == 2){sprite = loadsprite("data/bgs/select/cursor04_pulse02.png");}
        if(player == 4 && frame == 3){sprite = loadsprite("data/bgs/select/cursor04_pulse03.png");}
        if(player == 4 && frame == 4){sprite = loadsprite("data/bgs/select/cursor04_pulse04.png");}
        if(player == 4 && frame == 5){sprite = loadsprite("data/bgs/select/cursor04_pulse05.png");}
        if(player == 4 && frame == 6){sprite = loadsprite("data/bgs/select/cursor04_pulse06.png");}
        if(player == 4 && frame == 7){sprite = loadsprite("data/bgs/select/cursor04_pulse07.png");}
        if(player == 4 && frame == 8){sprite = loadsprite("data/bgs/select/cursor04_pulse08.png");}
        if(player == 4 && frame == 9){sprite = loadsprite("data/bgs/select/cursor04_pulse09.png");}
        if(player == 4 && frame == 10){sprite = loadsprite("data/bgs/select/cursor04_pulse10.png");}
        if(player == 4 && frame == 11){sprite = loadsprite("data/bgs/select/cursor04_pulse11.png");}
        setglobalvar(key, sprite);
    }
    if(sprite != NULL()){drawsprite(sprite, x, y, 2001, 0);}
}

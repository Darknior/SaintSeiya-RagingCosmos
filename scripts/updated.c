#import "data/scripts/library/cloud_scroll.c"
#import "data/scripts/library/greek_frame.c"
#import "data/scripts/pause_levels.c"
#import "data/scripts/pause_sanctuary.c"
#import "data/scripts/localization.c"
#import "data/scripts/native_localization_catalog.c"
#import "data/scripts/library/dialog_positions.c"
#import "data/scripts/interface.c"
#import "data/scripts/common/effect_tint.c"
#import "data/scripts/library/health_portrait.c"
#import "data/scripts/story_results.c"
void drawGoScepter()
{
    if(!openborvariant("in_level") || openborvariant("game_paused"))return;
    int ascent=get_level_property(NULL(),openborconstant("LEVEL_PROPERTY_NAME"))=="data/levels/temple2C-road.txt";
    int left=0;
    if(ascent){
        // The ascent starts on the right, with a landing every 735 pixels.
        int travel=7514-trunc(openborvariant("ypos"));
        int landing=trunc((travel+175)/735);
        if(landing>=10 || travel-landing*735>300 || openborvariant("textbox") ||
           openborvariant("count_enemies")>0 || openborvariant("elapsed_time")<20)return;
        left=(landing%2)==0;
    }else{
        if(!openborvariant("showgo"))return;
        int direction=get_level_property(NULL(),openborconstant("LEVEL_PROPERTY_SCROLL_DIRECTION"));
        left=direction & 8;
        if(!left && !(direction & 2))return;
    }

    int frame=trunc(openborvariant("elapsed_time") * 20.0 / openborvariant("game_speed")) % 10;
    void side="right";
    int x=openborvariant("hresolution")-150;
    if(left){
        side="left";
        x=6;
    }
    changedrawmethod(NULL(),"reset",1);
    // Extend only the straight shaft. Clip the small baked-in label off the handle.
    void staff=localizationCachedSprite("data/sprites/go-scepter/"+side+"-"+frame+".png",NULL());
    void gold=localizationCachedSprite("data/sprites/go-gold.png","data/sprites/go-gold-mask.png");
    void shine=localizationCachedSprite("data/sprites/shine-go.png","data/sprites/shine-go-mask.png");
    if(staff==NULL() || gold==NULL() || shine==NULL())return;
    int seam=60;
    int firstY=160;
    int lastY=144;
    if(left){
        seam=84;
        firstY=144;
        lastY=160;
    }
    changedrawmethod(NULL(),"enabled",1);
    if(ascent){
        // Assemble the staff before rotating, keeping the lettering upright.
        void buffer=getlocalvar("ascent_staff");
        if(buffer==NULL()){
            buffer=allocscreen(144,50);
            setlocalvar("ascent_staff",buffer);
        }
        clearscreen(buffer);
        changedrawmethod(NULL(),"clip",0,firstY-144,seam,194-firstY);
        drawspritetoscreen(staff,buffer,0,0);
        changedrawmethod(NULL(),"clip",seam,lastY-144,144-seam,194-lastY);
        drawspritetoscreen(staff,buffer,32,0);
        changedrawmethod(NULL(),"reset",1);
        changedrawmethod(NULL(),"enabled",1);
        changedrawmethod(NULL(),"centerx",72);
        changedrawmethod(NULL(),"centery",25);
        changedrawmethod(NULL(),"rotate",left ? 35 : 325);
        changedrawmethod(NULL(),"transbg",1);
        drawscreen(buffer,x+72,192,10000);
    }else{
        changedrawmethod(NULL(),"clip",x,firstY,seam,194-firstY);
        drawsprite(staff,x,144,10000);
        changedrawmethod(NULL(),"clip",x+seam,lastY,144-seam,194-lastY);
        drawsprite(staff,x+32,144,10000);
    }
    changedrawmethod(NULL(),"reset",1);

    // Native-size glyphs and coverage masks keep the dark outline antialiased.
    int labelX=x+35;
    int labelY=117;
    if(ascent){
        labelX=x+(left ? 72 : 0);
        labelY=143;
    }
    drawsprite(gold,labelX,labelY,10001);
    changedrawmethod(NULL(),"enabled",1);
    int sweep=trunc(openborvariant("elapsed_time")*96.0/openborvariant("game_speed"))%118-17;
    if(left)sweep=75-sweep;
    changedrawmethod(NULL(),"clip",labelX+sweep-5,labelY,11,28);
    changedrawmethod(NULL(),"alpha",6);
    drawsprite(shine,labelX,labelY,10002);
    changedrawmethod(NULL(),"clip",labelX+sweep-2,labelY,4,28);
    changedrawmethod(NULL(),"alpha",0);
    drawsprite(shine,labelX,labelY,10003);
    changedrawmethod(NULL(),"reset",1);
}

void zoom()
{
   void vscreen = openborvariant("vscreen");
   int maxz=openborvariant("PLAYER_MAX_Z")+1000;
   int zoom_value=getglobalvar("zoomvalue");
   int zoom_x=getglobalvar("zoomx");
   int zoom_y=getglobalvar("zoomy");
   void ent=getglobalvar("zoomentity");
   int px=getentityproperty(ent,"x") +  zoom_x - openborvariant("xpos");
   int py=getentityproperty(ent,"z") + zoom_y - openborvariant("ypos") - getentityproperty(ent,"a");
   void zoom_scr = getglobalvar("zoomscreen");
   if(!zoom_scr){
      zoom_scr = allocscreen(openborvariant("hResolution"),openborvariant("vResolution"));
      setglobalvar("zoomscreen",zoom_scr);
   }
   clearscreen(zoom_scr);

   //draw what we need 
   drawspriteq(zoom_scr,0,openborconstant("MIN_INT"),maxz,0,0);
   //setup drawMethod
   changedrawmethod(NULL(),"reset",1);
   changedrawmethod(NULL(),"enabled",1);
   changedrawmethod(NULL(),"scalex",zoom_value);
   changedrawmethod(NULL(),"scaley",zoom_value);
   changedrawmethod(NULL(),"centerx",px);
   changedrawmethod(NULL(),"centery",py);
   //Draw the resized customized screen to main screen.
   drawscreen(zoom_scr,px,py, maxz+1);
   changedrawmethod(NULL(),"enabled", 0);
   drawspriteq(vscreen, 0, maxz+1,maxz+1, 0, 0);
   drawspriteq(vscreen, 0, maxz+2,openborconstant("MAX_INT"), 0, 0);
   clearspriteq();
}


void main(){//MAIN START
    if(drawStoryResults())return;
    scrollLevelClouds();
    pauseSanctuaryMusic();
    // Keep the custom guide alive even when the native menu times out.
    if(getglobalvar("ui_main_guide")){
        if(openborvariant("in_level") && openborvariant("game_paused")==2){
            // The engine suspends key scripts while the level is paused.
            int player;
            for(player=0;player<4;player++)uiInput(player);
        }
        interfaceDraw();
        if(!getglobalvar("ui_main_guide") && openborvariant("game_paused")==2){
            pauseSanctuaryDraw(getglobalvar("pause_map_selection"),0);
        }
        return;
    }
    if(pauseSanctuaryMenu()){
        if(getglobalvar("pause_guide_requested")){
            setglobalvar("pause_guide_requested",NULL());
            uiOpenGuide();
            interfaceDraw();
        }
        return;
    }
    if(pauseLevelSelect())return;
    drawGoScepter();
    if(openborvariant("in_titlescreen") || openborvariant("in_menuscreen")){
        setglobalvar("versus_round_started",NULL());
        setglobalvar("versus_score1",NULL());
        setglobalvar("versus_score2",NULL());
        setglobalvar("versus_result_until",NULL());
        setglobalvar("versus_winner",NULL());
    }
    if(openborvariant("in_titlescreen") && !openborvariant("in_level") && getglobalvar("clearAll")!=NULL()){
        void openingPlayed = getglobalvar("ui_opening_played");
        uiRelease();clearlocalvar();clearglobalvar();
        if(openingPlayed != NULL())setglobalvar("ui_opening_played", openingPlayed);
    }
    // Hall of Fame: retain native scores, replace only the background.
    if(openborvariant("in_halloffamescreen")){
        if(getglobalvar("screen")==NULL())setglobalvar("screen",allocscreen(openborvariant("hresolution"),openborvariant("vresolution")));
        void hs=getglobalvar("screen");
        clearscreen(hs);
        changedrawmethod(NULL(),"reset",1);
        drawsprite(loadsprite("data/bgs/hiscore.gif"),0,0,1000000001);
        drawspriteq(hs,0,1000000001,1000000001,0,0);
        drawspriteq(hs,0,openborconstant("MAX_INT")/10,1000000000,0,0);
        drawspriteq(hs,0,1000000002,openborconstant("MAX_INT"),0,0);
        changedrawmethod(NULL(),"reset",1);
        drawscreen(hs,0,0,openborconstant("MAX_INT"));
        drawspriteq(openborvariant("vscreen"),0,openborconstant("MAX_INT"),openborconstant("MAX_INT"),0,0);
        clearspriteq();
        return;
    }
    if(interfaceDraw()) return;
    restoreClosedDialog();
    if(!openborvariant("in_menuscreen")){
        localizeFighterLabels();
        tintEntities();
    }
   if(getglobalvar("zoomentity"))
   {
      zoom();        
   }
   
void counter= getlocalvar("counter");  // Set a variable to trigger the spawn on and off (title)
void counter2= getlocalvar("counter2");  // Set a variable to trigger the spawn on and off (select)
void counter3= getlocalvar("counter3");  // Set a variable to trigger the spawn on and off (select)
if(openborvariant("in_menuscreen")) // Check if the game is in menu screen
  {counter = setlocalvar("counter",0); }
	if((openborvariant("in_titlescreen")) &&(counter!=1)) // Check the variable to avoid double spawn
		{void subent;
		loadmodel("bgtitle"); // name of the entity to be loaded
        clearspawnentry(); // clean the spawn entry
		setspawnentry("name", "bgtitle"); // define the entity to be spawn
		setspawnentry("coords", 1,0,-1); // set the position of the entity
		subent=spawn();  //  spawn the entity
		changeentityproperty(subent, "position", 1,0,-1); //for safe, set again the position
		counter = setlocalvar("counter",1); // turn on the variable, blocking a new spawn to be made
	} 

if(openborvariant("in_menuscreen")) // Check if the game is in menu screen
  {counter2 = setlocalvar("counter2",0); }
	if((openborvariant("in_selectscreen")) &&(counter2!=1)) // Check the variable to avoid double spawn
		{void subent;
		loadmodel("bgselect"); // name of the entity to be loaded
		clearspawnentry();
		setspawnentry("name", "bgselect");
		subent = spawn();
		changeentityproperty(subent, "position", 0, 0, 0);
		changeentityproperty(subent, "direction", 1);		
      counter2 = setlocalvar("counter2",1); // turn on the variable, blocking a new spawn to be made
	}	

// if(openborvariant("in_menuscreen")) // Check if the game is in menu screen
//   {counter3 = setlocalvar("counter3",0); }
// 	if((openborvariant("in_options")) &&(counter3!=1)) // Check the variable to avoid double spawn
// 		{void subent;
// 		loadmodel("options"); // name of the entity to be loaded
//         clearspawnentry(); // clean the spawn entry
// 		setspawnentry("name", "options"); // define the entity to be spawn
// 		setspawnentry("coords", 1,0,-1); // set the position of the entity
// 		subent=spawn();  //  spawn the entity
// 		changeentityproperty(subent, "position", 1,0,-1); //for safe, set again the position
// 		counter3 = setlocalvar("counter3",1); // turn on the variable, blocking a new spawn to be made
// 	}

	if(openborvariant("in_titlescreen")){

		//FREE PORTRAIT IMAGES
		if(getglobalvar("seiya1") != NULL()){free(getglobalvar("seiya1"));setglobalvar("seiya1",NULL());}
		if(getglobalvar("seiya2") != NULL()){free(getglobalvar("seiya2"));setglobalvar("seiya2",NULL());}
		if(getglobalvar("seiya3") != NULL()){free(getglobalvar("seiya3"));setglobalvar("seiya3",NULL());}
		if(getglobalvar("aldebaran1") != NULL()){free(getglobalvar("aldebaran1"));setglobalvar("aldebaran1",NULL());}
		if(getglobalvar("aldebaran2") != NULL()){free(getglobalvar("aldebaran2"));setglobalvar("aldebaran2",NULL());}
		if(getglobalvar("aldebaran3") != NULL()){free(getglobalvar("aldebaran3"));setglobalvar("aldebaran3",NULL());}
		if(getglobalvar("aldebaran4") != NULL()){free(getglobalvar("aldebaran4"));setglobalvar("aldebaran4",NULL());}
		if(getglobalvar("aldebaran5") != NULL()){free(getglobalvar("aldebaran5"));setglobalvar("aldebaran5",NULL());}
		if(getglobalvar("screen") != NULL()){free(getglobalvar("screen"));setglobalvar("screen",NULL());}
        if(getglobalvar("menu_text_screen") != NULL()){free(getglobalvar("menu_text_screen"));setglobalvar("menu_text_screen",NULL());}

		//SCRIPT USED TO CLEAR ALL VARIABLES AND ASSETS
		

		//WORKS WITH "SELECT SCREEN" FUNCTIONS
		if(getglobalvar("previewCol0") == NULL()){
			setglobalvar("previewCol0", 1);
			setglobalvar("previewCol1", 1);
			setglobalvar("previewCol2", 1);
			setglobalvar("previewCol3", 1);
			setglobalvar("previewLine0", 1);
			setglobalvar("previewLine1", 1);
			setglobalvar("previewLine2", 1);
			setglobalvar("previewLine3", 1);
		}
	}
	
	if(openborvariant("in_menuscreen") && !openborvariant("in_halloffamescreen")){

		//SET THE "CLEARALL" FLAG TO 1
		if(getglobalvar("clearAll") == NULL()){setglobalvar("clearAll", 1);}
		menuScreen();

	}

	//IN LEVEL
	if(openborvariant("in_level")){
		drawOverlay();


		drawRush();
		timeOver();
		quakeEffect();
	}
	
}// MAIN END

// The native mode picker centres five rows at an 11-pixel pitch.
// Read the rendered glyphs so translations and the selection tint stay native.
int modeRowStart(void screen, int top)
{
    int x;int y;
    for(x=264;x<432;x+=3){
        if(getgfxproperty(screen,"pixel",x,top+5) || getgfxproperty(screen,"pixel",x,top+3)){
            int col;
            for(col=x-12;col<=x;col++){
                for(y=top+1;y<top+10;y++){
                    if(getgfxproperty(screen,"pixel",col,y))return col;
                }
            }
        }
    }
    return -1;
}

void drawModeRows(void screen, int layer)
{
    int row;
    int first=modeRowStart(screen,241);
    if(first<0){
        drawscreen(screen,-405,-129,layer);
        return;
    }
    changedrawmethod(NULL(),"clip",0,0,864,232);
    drawscreen(screen,-405,-129,layer);
    for(row=0;row<5;row++){
        int start=first;
        if(row>0)start=modeRowStart(screen,241+row*11);
        int top=232+row*33/2;
        int bottom=232+(row+1)*33/2;
        changedrawmethod(NULL(),"clip",0,top,864,bottom-top);
        drawscreen(screen,start<0 ? -405 : 56-(start*3+1)/2,-129,layer);
    }
    changedrawmethod(NULL(),"clip",0,314,864,172);
    drawscreen(screen,-405,-129,layer);
    changedrawmethod(NULL(),"clip",0,0,0,0);
}


void menuScreen()
{//Draw a menu screen with and allow to customize positions
	void vScreen	= openborvariant("vscreen");
	float scaleX	= 256;
	float scaleY	= 256;
	float xMenu		= -216;

	float yMenu		= 0;
    if(openborvariant("in_options")){yMenu=30;xMenu=-170;}
    if(openborvariant("in_control_options"))yMenu=60;
	float xBar = openborvariant("in_new_game") ? -146 : -100;
	float yBar		= 0;
	int z			= 1000000001;

		//DRAW BACKGROUND
		drawspriteq(vScreen, 0, openborconstant("MIN_INT"), openborconstant("MAX_INT")/3000000000, 0, 0);

		//DRAW MENU
		drawspriteq(vScreen, 0, openborconstant("MAX_INT")/2000000000, openborconstant("MAX_INT")/1000000000, xBar, yBar);
        if(getglobalvar("menu_text_screen")==NULL())setglobalvar("menu_text_screen",allocscreen(openborvariant("hresolution"),openborvariant("vresolution")));
        clearscreen(getglobalvar("menu_text_screen"));
        drawspriteq(getglobalvar("menu_text_screen"),0,openborconstant("MAX_INT")/10,openborconstant("MAX_INT"),0,0);
        int rootMenu = !openborvariant("in_control_options") && !openborvariant("in_options") && !openborvariant("in_new_game") && !openborvariant("in_load_game") && !openborvariant("in_start_game");
        changedrawmethod(NULL(),"reset",1);changedrawmethod(NULL(),"enabled",1);
        changedrawmethod(NULL(),"scalex",384);changedrawmethod(NULL(),"scaley",384);changedrawmethod(NULL(),"transbg",1);
        if(openborvariant("in_control_options")){
            changedrawmethod(NULL(),"scalex",320);
            changedrawmethod(NULL(),"scaley",320);
            drawscreen(getglobalvar("menu_text_screen"),-297,7,z+2);
        }else if(openborvariant("in_system_options")){
            changedrawmethod(NULL(),"scalex",282);
            changedrawmethod(NULL(),"scaley",320);
            drawscreen(getglobalvar("menu_text_screen"),-226,-14,z+2);
        }else if(openborvariant("in_options") && (openborvariant("in_video_options") || openborvariant("in_sound_options") || openborvariant("in_cheat_options"))){
            changedrawmethod(NULL(),"scalex",282);
            changedrawmethod(NULL(),"scaley",320);
            drawscreen(getglobalvar("menu_text_screen"),-226,-44,z+2);
        }else if(openborvariant("in_options")){
            drawscreen(getglobalvar("menu_text_screen"),-405,-132,z+2);
        }else{
            if(openborvariant("in_new_game"))drawModeRows(getglobalvar("menu_text_screen"),z+2);
            else drawscreen(getglobalvar("menu_text_screen"),-405,rootMenu ? -185 : -129,z+2);
        }
        drawspriteq(vScreen,0,z+1,z+2,0,0);
        uiTitleLogo(137,z+3);
        drawspriteq(vScreen,0,z+3,z+10,0,0);


    changedrawmethod(NULL(),"reset",1);
    clearspriteq();
}

// Draw the background twice with 50% blending: resulting opacity 75%.
void hudBackground(void sprite, int x, int y, int z)
{
    setdrawmethod(NULL(),1,256,256,0,0,0,6);
    drawsprite(sprite,x,y,z-3);
    drawsprite(sprite,x,y,z-2);
    drawsprite(sprite,x,y,z-1);
    setdrawmethod(NULL(),0,256,256,0,0,0,0);
}

void hudGradientBar(void sprite, int x, int y, int width, int fullWidth, int z)
{
    if(width <= 0 || fullWidth <= 0)return;
    if(width > fullWidth)width = fullWidth;
    int scale = (width*256+fullWidth-1)/fullWidth;
    setdrawmethod(NULL(),1,scale,256,0,0,0,0);
    drawsprite(sprite,x,y,z);
    setdrawmethod(NULL(),0,256,256,0,0,0,0);
}

void drawOverlay()
{//Draw image for overlay effect in lifebar
            if(getglobalvar("hudCosmosFill") == NULL()){setglobalvar("hudCosmosFill", loadsprite("data/sprites/hudCosmosFill.png"));}
            if(getglobalvar("hudCosmosStar") == NULL()){setglobalvar("hudCosmosStar", loadsprite("data/chars/hyoga/palettes/iconmphalf.png"));}
            if(getglobalvar("hudEnemyFill") == NULL()){setglobalvar("hudEnemyFill", loadsprite("data/sprites/hudEnemyFill.png"));}
            if(getglobalvar("hudEnergyFill") == NULL()){setglobalvar("hudEnergyFill", loadsprite("data/sprites/hudEnergyFill.png"));}
			if(getglobalvar("hudBack1") == NULL()){setglobalvar("hudBack1", loadsprite("data/sprites/hudback1.png"));}
            if(getglobalvar("hudBack2") == NULL()){setglobalvar("hudBack2", loadsprite("data/sprites/hudback2.png"));}
            if(getglobalvar("charIcon1") == NULL()){setglobalvar("charIcon1", loadsprite("data/sprites/charicon1.png"));}
			if(getglobalvar("charIcon2") == NULL()){setglobalvar("charIcon2", loadsprite("data/sprites/charicon2.png"));}
			if(getglobalvar("lifebar1") == NULL()){setglobalvar("lifebar1", loadsprite("data/sprites/lifebar1.png"));}
			if(getglobalvar("lifebar2") == NULL()){setglobalvar("lifebar2", loadsprite("data/sprites/lifebar2.png"));}
			if(getglobalvar("mpbar") == NULL()){setglobalvar("mpbar", loadsprite("data/sprites/mpbar.png"));}
	void player1 = getplayerproperty(0, "entity");
	void player2 = getplayerproperty(1, "entity");
	void player3 = getplayerproperty(2, "entity");
	void player4 = getplayerproperty(3, "entity");
	
	if(!openborvariant("pause")){
		overlayFunction(player1, 0);
		overlayFunction(player2, 1);
		overlayFunction(player3, 2);
		overlayFunction(player4, 3);
	}
}

void overlayFunction(void player, int pIndex)
{//Script used to reduce code size
	int addTimer = 140;

	//USED FOR PLAYERS ALREADY IN-GAME
	if(player != NULL()){
		void type	= getentityproperty(player, "type");
		int exists	= getentityproperty(player, "exists");
		
		//DETECTS IF THE DEFINED PLAYER IS IN-GAME AND ALIVE
		if(exists){
			void target	= getentityproperty(player, "opponent");
			int noLife	= getentityproperty(target, "nolife");
			int xPos	= 4;
			int xDif	= 180;
			int xAdd	= xDif*pIndex;
			int yPos1	= 4;
			int yPos2	= 122;
			int yAdd1	= 63;
			int yAdd2	= 78;
			int yAdd3	= 27;
			int yText1	= 80;
			int yText2	= 97;
			int layer1	= 10000;
			int layer2	= 60000;
			int layer3	= 50000;

			//ADDITIONAL SPACE FOR THE TIMER
			if(pIndex >= 2){xAdd = xAdd+addTimer;}

			//LOAD ASSETS

			//PLAYERS OVERLAY
			setdrawmethod(NULL(),0,256,256,0,0,0,0);
			hudBackground(getglobalvar("hudBack1"), xPos+xAdd, yPos1, layer1);
			drawsprite(getglobalvar("charIcon1"), xPos+xAdd, yPos1, layer1); //PLAYER CHARACTER ICON OVERLAY
            void bronze = getentityproperty(player, "defaultname");
            if(bronze == "seiya" || bronze == "shiryu" || bronze == "hyoga" ||
               bronze == "shun" || bronze == "ikki"){
                drawHealthPortrait(player, bronze, getentityproperty(player, "health"),
                                   getentityproperty(player, "maxhealth"), xPos+xAdd+22, yPos1+24, layer1+1, 0);
            }
			setdrawmethod(NULL(),1,256,256,0,0,0,2);
			drawstring(xPos+xAdd+18, 1+yText1, 0, nativeText("Cosmos"), layer1);
            if(getglobalvar("ui_lang") == 1){
                void label = getglobalvar("hudEnergyFrench");
                if(typeof(label) != openborconstant("VT_PTR")){
                    label = loadsprite("data/sprites/localization/fr-text/energy.png",
                                      "data/sprites/localization/fr-text/energy-mask.png");
                    if(typeof(label) == openborconstant("VT_PTR"))setglobalvar("hudEnergyFrench", label);
                }
                if(typeof(label) == openborconstant("VT_PTR")){
                    setdrawmethod(NULL(),0,256,256,0,0,0,0);
                    drawsprite(label, xPos+xAdd+18, yText2-1, layer1);
                    setdrawmethod(NULL(),1,256,256,0,0,0,2);
                }else{
                    drawstring(xPos+xAdd+18, 1+yText2, 0, "Sante", layer1);
                }
            }else{
                drawstring(xPos+xAdd+18, 1+yText2, 0, nativeText("Energy"), layer1);
            }

			//DRAW CUSTOM LIFE BARS
			int pIndex		= getentityproperty(player, "playerindex");
			int maxPLife	= getentityproperty(player, "maxhealth");
			int maxELife	= getentityproperty(target, "maxhealth");
			int pLife		= getentityproperty(player, "health");
			int eLife		= getentityproperty(target, "health");
			int maxMp		= getentityproperty(player, "maxmp");
			int mp			= getentityproperty(player, "mp");
			int xPLife		= 88;
			int xELife		= 62;
			int xMp			= 88;
			int yPLife		= 100;
			int yELife		= 158;
			int yMp			= 83;
			float xLSize	= 81; //BAR WIDTH INCREASE FACTOR, MORE VALUE IS MORE SIZE (PLAYER LIFE)
			float xESize	= 96; //BAR WIDTH INCREASE FACTOR, MORE VALUE IS MORE SIZE (ENEMY LIFE)
			float xMSize	= 60; //BAR WIDTH INCREASE FACTOR, MORE VALUE IS MORE SIZE (PLAYER MP)
			float ySize		= 7; //BAR HEIGHT INCREASE FACTOR, MORE VALUE IS MORE SIZE

			//PLAYERS
			if(pLife > 0){

				//LIFE BAR
				pLife		= (pLife*xLSize)/(maxPLife); //CALCULATE REMAINING LIFE BAR SIZE
				maxPLife	= (maxPLife*xLSize)/(maxPLife); //CALCULATE MAX LIFE BAR SIZE
				hudGradientBar(getglobalvar("hudEnergyFill"), xPLife+xAdd, yPLife, pLife, xLSize, layer3); // LIFE REMAINING
				
				if(maxMp > 0){
					hudGradientBar(getglobalvar("hudCosmosFill"), xMp+xAdd, yMp, mp*xMSize/maxMp, xMSize, layer3);
					// The source sprite places the star at (74, 81).
					if(mp*2 >= maxMp){
						drawsprite(getglobalvar("hudCosmosStar"), xMp+xAdd+xMSize-70, yMp-83, layer3);
					}
					if(mp >= maxMp){
						drawsprite(getglobalvar("hudCosmosStar"), xMp+xAdd+xMSize-59, yMp-83, layer3);
					}
				}
			}
			
			//OPPONENTS
			if(target != NULL()){
				if(type == openborconstant("TYPE_PLAYER")){
					if(!noLife){ //ENEMIES

						//OPPONENTS OVERLAY
						setdrawmethod(NULL(),0,256,256,0,0,0,0);
						hudBackground(getglobalvar("hudBack2"), xPos+xAdd, yPos2, layer1);
						drawsprite(getglobalvar("charIcon2"), xPos+xAdd, yPos2, layer1); //OPPONENT CHARACTER ICON OVERLAY
						setdrawmethod(NULL(),1,256,256,0,0,0,2);

						//LIFE BAR
						if(pLife > 0){
							eLife		= (eLife*xESize)/(maxELife); //CALCULATE REMAINING LIFE BAR SIZE
							maxELife	= (maxELife*xESize)/(maxELife); //CALCULATE MAX LIFE BAR SIZE
							hudGradientBar(getglobalvar("hudEnemyFill"), xELife+xAdd, yELife, eLife, 96, layer3); // LIFE REMAINING
						}
					}
				}
			}
		}
	}
	else //USED FOR PLAYERS JOINING IN A GAME
	if(getplayerproperty(pIndex, "joining")){
		int xPos	= 4;
		int xDif	= 180;
		int xAdd	= xDif*pIndex;
		int yPos1	= 4;
		int layer1	= 10000;

		//ADDITIONAL SPACE FOR THE TIMER
		if(pIndex >= 2){xAdd = xAdd+addTimer;}

		setdrawmethod(NULL(),0,256,256,0,0,0,0);
		hudBackground(getglobalvar("hudBack1"), xPos+xAdd, yPos1, layer1);
		drawsprite(getglobalvar("charIcon1"), xPos+xAdd, yPos1, layer1); //PLAYER CHARACTER ICON OVERLAY
	}
}


void timeOver()
{//Draw time over message and reset the current branch
	void branch	= openborvariant("current_branch");
	float reset	= getglobalvar("reseTimer");
	float time	= openborvariant("elapsed_time");

	//DRAW THE TIME OVER MESSAGE
	if(reset != NULL()){
		void vSpawn;
		void str	= "time_over";
		float xPos	= openborvariant("xpos");
		float hRes	= openborvariant("hresolution");
		float vRes	= openborvariant("vresolution");
		int font	= 0;
		int layer	= 1001;

        void message=nativeText("TIME OVER");
        drawstring((hRes-strwidth(message,7))/2,vRes/2,7,message,layer);
        setglobalvar("timeOver",1);
		changeopenborvariant("game_time", 50);
		//drawstring((hRes-strwidth(str, font))/2, vRes/2, font, str, layer);
	}

	//RESET THE CURRENT LEVEL
	if(time > reset){
		setglobalvar("timeOver", NULL());
		setglobalvar("reseTimer", NULL());
		jumptobranch(branch, 1);
	}
}

void drawRush()
{//Draw rush counter
	if(getglobalvar("lockButton") == 1 || getglobalvar("line1")){return;}

	void player1 = getplayerproperty(0, "entity");
	void player2 = getplayerproperty(1, "entity");
	void player3 = getplayerproperty(2, "entity");
	void player4 = getplayerproperty(3, "entity");
	
	if(!openborvariant("in_options")){
		rushFunction(player1);
		rushFunction(player2);
		rushFunction(player3);
		rushFunction(player4);
	}
}

void rushFunction(void player)
{//Script used to reduce code size
	
	if(player != NULL()){
		void text;
		float time		= openborvariant("elapsed_time");
		float xPos		= openborvariant("xpos");
		float yPos		= openborvariant("ypos");
		float screen	= openborvariant("gfx_y_offset");
		int dir			= getentityproperty(player, "direction");
		int x			= getentityproperty(player, "x");
		int y			= getentityproperty(player, "y");
		int z			= getentityproperty(player, "z");
		int rush		= getentityproperty(player, "rush_count");
		int xRight		= 25;
		int xLeft		= 25;
		int yDif		= 130;
		int font		= 8;
		int layer		= 1001;
		int minRush		= 2;
		int divider		= 40;

		if(rush >= minRush){
			int scale = 256;

			if(getentityvar(player, "rushScreen") == NULL()){
				setentityvar(player, "rushScreen", allocscreen(100, 100));
			}

			if(getentityvar(player, "rushFont") > time){
				scale = scale*(getentityvar(player, "rushFont") - time)/divider;
				if(scale < 256){scale = 256;}
			}

			text = rush+"__"+nativeText("HITS");
			x = x-xPos-(strwidth(text, font)/2);
			y = z-yPos+screen-y-yDif;

			clearscreen(getentityvar(player, "rushScreen"));
			changedrawmethod(NULL(),"reset", 1);
			changedrawmethod(NULL(),"enabled", 1);
			changedrawmethod(NULL(),"scalex", scale);
			changedrawmethod(NULL(),"scaley", scale);
			changedrawmethod(NULL(),"transbg", 1);
			drawstringtoscreen(getentityvar(player, "rushScreen"), 0, 0, font, text);
			drawscreen(getentityvar(player, "rushScreen"), x-(scale/divider), y-(scale/divider), openborvariant("PLAYER_MAX_Z"));
		}
	}
}

void quakeEffect()
{//Custom scripted quake
	void type		= getglobalvar("quakeType");
	float time		= openborvariant("elapsed_time");
	float intensity	= getglobalvar("quakeIntensity"); //SCREEN MOVEMENT IN PIXELS
	float delay		= getglobalvar("quakeDelay"); //DELAY BETWEEN EVERY SHAKE EVENT
	float duration	= getglobalvar("quakeDuration"); //TOTAL QUAKE DURATION ONLY USED BY THE "REGULAR" TYPE
	int reset		= 0; //FINISH THE QUAKE EFFECT, DON'T CHANGE THIS!!!!!
	int reduce		= 1;

	//GRADUAL EFFECT, DURATION IS MANAGED BY INTENSITY
	if(type == "gradual"){
		if(time > getglobalvar("quakeEnable")){

			//SIMPLE SWITCH TO ALTERNATE BETWEEN SHAKE/NO-SHAKE
			if(getglobalvar("quakeSwitch") == NULL()){
				setglobalvar("quakeSwitch", 1);
			}
			else
			{
				setglobalvar("quakeSwitch", NULL());
			}

			//APPLY SHAKE EFFECT IN THE CURRENT LEVEL, AVOID NEGATIVE NUMBERS
			if(getglobalvar("quakeIntensity") > 0){
				if(getglobalvar("quakeSwitch") == 1){
					changeopenborvariant("gfx_y_offset_adj", getglobalvar("quakeIntensity"));
					setglobalvar("quakeIntensity", getglobalvar("quakeIntensity")-duration);
				}
				else
				{
					changeopenborvariant("gfx_y_offset_adj", reset);
				}
				setglobalvar("quakeEnable", time+delay);
			}else

			//CLEAR ALL QUAKE VARIABLES AT THE END OF THE QUAKE EFFECT 
			{
				changelevelproperty("quake", reset);
				changeopenborvariant("gfx_y_offset_adj", reset);
				setglobalvar("quakeEnable", NULL());
				setglobalvar("quakeType", NULL());
				setglobalvar("quakeIntensity", NULL());
				setglobalvar("quakeDelay", NULL());
				setglobalvar("quakeDuration", NULL());
				setglobalvar("quakeSwitch", NULL());
			}
		}
	}else

	//REGULAR EFFECT, DURATION IS MANAGED BY TIME
	if(type == "regular"){
		if(time > getglobalvar("quakeEnable")){

			//SIMPLE SWITCH TO ALTERNATE BETWEEN SHAKE/NO-SHAKE
			if(getglobalvar("quakeSwitch") == NULL()){
				setglobalvar("quakeSwitch", 1);
			}
			else
			{
				setglobalvar("quakeSwitch", NULL());
			}

			//APPLY SHAKE EFFECT IN THE CURRENT LEVEL, AVOID NEGATIVE NUMBERS
			if(getglobalvar("quakeDuration") > 0){
				if(getglobalvar("quakeSwitch") == 1){
					changeopenborvariant("gfx_y_offset_adj", getglobalvar("quakeIntensity"));
					setglobalvar("quakeDuration", getglobalvar("quakeDuration")-reduce);
				}
				else
				{
					changeopenborvariant("gfx_y_offset_adj", reset);
				}
				setglobalvar("quakeEnable", time+delay);
			}else

			//CLEAR ALL QUAKE VARIABLES AT THE END OF THE QUAKE EFFECT 
			{
				changelevelproperty("quake", reset);
				changeopenborvariant("gfx_y_offset_adj", reset);
				setglobalvar("quakeEnable", NULL());
				setglobalvar("quakeType", NULL());
				setglobalvar("quakeIntensity", NULL());
				setglobalvar("quakeDelay", NULL());
				setglobalvar("quakeDuration", NULL());
				setglobalvar("quakeSwitch", NULL());
			}
		}
	}
}
void tintEntities()
{
    int i;
    int count = openborvariant("ent_max");
    for(i = 0; i < count; i++){
        void entity = getentity(i);
        effect_tint(entity);

        if(entity && (getentityvar(entity, "fall_dust_shown") ||
                      getentityvar(entity, "ground_blood_shown")) &&
           !getentityproperty(entity, "aiflag", "falling") &&
           getentityproperty(entity, "tossv") == 0 &&
           getentityproperty(entity, "y") <= getentityproperty(entity, "base")){
            setentityvar(entity, "fall_dust_shown", NULL());
            if(!getentityproperty(entity, "dead")){
                setentityvar(entity, "ground_blood_shown", NULL());
            }
        }
    }
}

void ondestroy()
{
    void staffBuffer=getlocalvar("ascent_staff");
    if(staffBuffer!=NULL())free(staffBuffer);
}

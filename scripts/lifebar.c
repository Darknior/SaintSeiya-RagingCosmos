#import "data/scripts/library/health_portrait.c"

void main()
{
	lifeBar();
}

void lifeBar()
{//Script used to manage bosses hud properties
	void self	= getlocalvar("self");
	int dead	= getentityproperty(self, "dead");
	void model = getentityproperty(self, "defaultname");
	if(model == "tremi" && !getentityvar(self, "tremi_cape_removed") &&
	   get_level_property(NULL(), openborconstant("LEVEL_PROPERTY_NAME")) == "data/levels/temple0.txt"){
		return;
	}
	
	int xLife = 225;
	int yLife = 461;
	int layer1 = 10000;
	if(getglobalvar("charIcon3") == NULL()){
		setglobalvar("charIcon3", loadsprite("data/sprites/charicon3.png"));
	}
	setdrawmethod(NULL(),0,256,256,0,0,0,0);
	drawsprite(getglobalvar("charIcon3"), xLife-1, yLife-47, layer1);
	// The scripted Gold Saint portrait owns the slot to avoid a native HUD overlay.
	if(model == "mu2") model = "mu";
	if(model == "Shura") model = "shura";

	int customPortrait = 0;
	if(model == "tremi" || model == "mu" || model == "aldebaran" || model == "gemini" ||
	   model == "deathmask" || model == "aiolia" || model == "shaka" ||
	   model == "milo" || model == "shura" || model == "camus" ||
	   model == "aphrodite" || model == "great_pope" || model == "saga"){
		customPortrait = drawHealthPortrait(self, model, getentityproperty(self, "health"),
		                                    getentityproperty(self, "maxhealth"), xLife+1, yLife-36, layer1+1, 1);
	}
	if(customPortrait) changeentityproperty(self, "iconposition", -1000, -1000);
	else changeentityproperty(self, "iconposition", xLife+1, yLife-36);

	//DETECTS IF THE ENTITY IS IN-GAME AND ALIVE
	if(!dead){

		//THE LIFEBAR POSITION DEFINES ALL OTHER ELEMENT'S POSITION
		int xName	= xLife+50;
		int yName	= yLife-9;
		int layer2	= 60000;
		int layer3	= 50000;

		//LOAD ASSETS
		if(getglobalvar("lifebar3") == NULL()){setglobalvar("lifebar3", loadsprite("data/sprites/lifebar3.png"));}			

		//ADJUST BOSSES HUD POSITION
		changeentityproperty(self, "lifeposition", 9999, 9999);
		changeentityproperty(self, "nameposition", xName, yName);

		setdrawmethod(NULL(),1,256,256,0,0,0,2);
		drawsprite(getglobalvar("lifebar3"), xLife+48, yLife+1, layer2); //BOSS LIFEBAR OVERLAY

		//DRAW CUSTOM LIFE BARS
		int maxLife	= getentityproperty(self, "maxhealth");
		int life	= getentityproperty(self, "health");
		float xSize	= 300; //BAR WIDTH INCREASE FACTOR, MORE VALUE IS MORE SIZE (PLAYER LIFE)
		float ySize	= 9; //BAR HEIGHT INCREASE FACTOR, MORE VALUE IS MORE SIZE

		//LIFE BAR
		if(life > 0){
			life	= (life*xSize)/(maxLife); //CALCULATE REMAINING LIFE BAR SIZE
			maxLife	= (maxLife*xSize)/(maxLife); //CALCULATE MAX LIFE BAR SIZE
			drawbox(xLife+49, yLife+1, life, ySize, layer3, rgbcolor(255,255,255), 0); //YELLOW BAR, LIFE REMAINING
		}
	}
	else
	{
		// Keep only the KO portrait while the defeated enemy is present.
		changeentityproperty(self, "lifeposition", 9999, 9999);
		changeentityproperty(self, "nameposition", 9999, 9999);
	}
}
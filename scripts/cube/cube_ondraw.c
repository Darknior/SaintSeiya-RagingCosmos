#import "data/scripts/lifebar.c"

void main()
{
	drawCube();
	lifeBar();
}

void drawCube()
{
	void self = getlocalvar("self");
	void rightSprite;
	void leftSprite;
	float time	= openborvariant("elapsed_time");
	float xPos	= openborvariant("xpos");
	float yPos	= openborvariant("ypos");
	float offsetX = 232;
	float offsetY = 325;
	float Px	= getentityproperty(self, "x");
	float Py	= getentityproperty(self, "y");
	float Pz	= getentityproperty(self, "z");
	float sprX	= Px-xPos-offsetX;
	float sprY	= Pz-yPos-Py-offsetY;
	int dead	= getentityproperty(self, "dead");
	int maxHp	= getentityproperty(self, "maxhealth");
	int damageR = getentityvar(self, "damageRight");
	int damageL = getentityvar(self, "damageLeft");
	int percent	= maxHp/10;

	//LOAD ALL SPRITES
	//RIGHT SIDE
	if(getglobalvar("R00") == NULL()){setglobalvar("R00", loadsprite("data/chars/cube/Right/R00.png"));}
	if(getglobalvar("R01") == NULL()){setglobalvar("R01", loadsprite("data/chars/cube/Right/R01.png"));}
	if(getglobalvar("R02") == NULL()){setglobalvar("R02", loadsprite("data/chars/cube/Right/R02.png"));}
	if(getglobalvar("R03") == NULL()){setglobalvar("R03", loadsprite("data/chars/cube/Right/R03.png"));}
	if(getglobalvar("R04") == NULL()){setglobalvar("R04", loadsprite("data/chars/cube/Right/R04.png"));}
	if(getglobalvar("R05") == NULL()){setglobalvar("R05", loadsprite("data/chars/cube/Right/R05.png"));}

	//LEFT SIDE
	if(getglobalvar("L00") == NULL()){setglobalvar("L00", loadsprite("data/chars/cube/Left/L00.png"));}
	if(getglobalvar("L01") == NULL()){setglobalvar("L01", loadsprite("data/chars/cube/Left/L01.png"));}
	if(getglobalvar("L02") == NULL()){setglobalvar("L02", loadsprite("data/chars/cube/Left/L02.png"));}
	if(getglobalvar("L03") == NULL()){setglobalvar("L03", loadsprite("data/chars/cube/Left/L03.png"));}
	if(getglobalvar("L04") == NULL()){setglobalvar("L04", loadsprite("data/chars/cube/Left/L04.png"));}
	if(getglobalvar("L05") == NULL()){setglobalvar("L05", loadsprite("data/chars/cube/Left/L05.png"));}
	
	//CALCULATE WHICH SPRITE WILL BE USED
	//RIGHT SIDE
	if(damageR < percent/2 || damageR == NULL())	{rightSprite = getglobalvar("R00");}
	if(damageR >= percent/2	&& damageR < percent)	{rightSprite = getglobalvar("R01");}
	if(damageR >= percent && damageR < percent*2)	{rightSprite = getglobalvar("R02");}
	if(damageR >= percent*2 && damageR < percent*3)	{rightSprite = getglobalvar("R03");}
	if(damageR >= percent*3 && damageR < percent*4)	{rightSprite = getglobalvar("R04");}
	if(damageR >= percent*4)	{rightSprite = getglobalvar("R05");}

	//LEFT SIDE
	if(damageL < percent/2 || damageL == NULL())	{leftSprite = getglobalvar("L00");}
	if(damageL >= percent/2	&& damageL < percent)	{leftSprite = getglobalvar("L01");}
	if(damageL >= percent && damageL < percent*2)	{leftSprite = getglobalvar("L02");}
	if(damageL >= percent*2 && damageL < percent*3)	{leftSprite = getglobalvar("L03");}
	if(damageL >= percent*3 && damageL < percent*4)	{leftSprite = getglobalvar("L04");}
	if(damageL >= percent*4)	{leftSprite = getglobalvar("L05");}

	//DRAW SPRITES ONLY IF THE CUBE IS "ALIVE"
	if(!dead){

		//SHAKE EFFECT AT EVERY DAMAGE DURING THE "PAIN" ANIMATION
		if(getentityproperty(self, "aiflag", "inpain")){
			if(time%2 == 0){sprX = sprX+2;}
		}

		//DRAW ALL SPRITES
        if(getglobalvar("libra_cube_hyoga_opaque") == NULL()){
            setglobalvar("libra_cube_hyoga_opaque", loadsprite("data/chars/cube/Hyoga_iced/hyoga-intact.png"));
        }
        if(getglobalvar("libra_cube_ground_shadow") == NULL()){
            setglobalvar("libra_cube_ground_shadow", loadsprite("data/chars/cube/cube-ground-shadow.png"));
        }
        void shadow = getglobalvar("libra_cube_ground_shadow");
        void hyoga = getglobalvar("libra_cube_hyoga_opaque");

        changedrawmethod(NULL(), "reset", 1);
        changedrawmethod(NULL(), "enabled", 1);
        changedrawmethod(NULL(), "alpha", 6);
        if(shadow != NULL()){
            drawsprite(shadow, Px - xPos - 94, Pz - yPos + 22, openborvariant("panel_z") + 1);
        }
        if(rightSprite != NULL()) drawsprite(rightSprite, sprX, sprY, Pz + 35);
        if(leftSprite != NULL()) drawsprite(leftSprite, sprX, sprY, Pz + 35);

        changedrawmethod(NULL(), "reset", 1);
        if(hyoga != NULL()) drawsprite(hyoga, sprX + 209, sprY + 162, Pz + 36);
	}
}
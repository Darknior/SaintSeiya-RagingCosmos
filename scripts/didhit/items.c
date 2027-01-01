#import "data/scripts/didhit/main.h"

void main()
{
	tintEffect(NULL(), "rainbow", 1.5, 1);
	showText();
}

void showText(void cosmos)
{
	void vSpawn;
	void self		= getlocalvar("self");
	void target		= getlocalvar("damagetaker");
	float x			= getentityproperty(target, "x");
	float y			= getentityproperty(target, "y");
	float z			= getentityproperty(target, "z");
	float xVel		= 0;
	float yVel		= getentityvar(self, "textVel");
	float zVel		= 0;
	float height	= 100;
	float duration	= getentityvar(self, "textTime");

	if(cosmos){
		x = getentityproperty(self, "x");
		y = getentityproperty(self, "y");
		z = getentityproperty(self, "z");
	}

	clearspawnentry();
	setspawnentry("name", "text");
	vSpawn = spawn();
	if(vSpawn==NULL())return;
	changeentityproperty(vSpawn, "position", x, z, y+height);
	if(cosmos){
		changeentityproperty(vSpawn, "lifespancountdown", duration*200);
		tossentity(vSpawn, yVel, xVel, zVel);
	}else{
		// Follow the collector while the label rises and holds above their head.
		bindentity(vSpawn,target,0,0,height,0,0);
		int ticks=openborvariant("game_speed");
		int riseTicks=trunc(ticks*0.65);
		int holdTicks=ticks*2;
		setentityvar(vSpawn,"pickupHold",holdTicks);
		setentityvar(vSpawn,"pickupStart",openborvariant("elapsed_time"));
		setentityvar(vSpawn,"pickupRise",riseTicks);
		changeentityproperty(vSpawn,"lifespancountdown",riseTicks+holdTicks+1);
	}
	setentityvar(vSpawn, "text", getentityvar(self, "text"));
	setentityvar(vSpawn, "font", getentityvar(self, "font"));
}
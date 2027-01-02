#import "data/scripts/library/corpse_palette.c"
#import "data/scripts/library/ground_blood.c"
#import "data/scripts/library/spawn.h"
#import "data/scripts/library/basic.h"
#import "data/scripts/dialogs/animation.c"
#import "data/scripts/main_grabs.c"
#import "data/scripts/updatelevel/temple11_water.c"

void keyint(void Ani, int Frame, void Key, int Hflag)
{// Change current animation if proper key is pressed or released
// Animation is changed to attack mode

    void self = getlocalvar("self");
    int Dir = getentityproperty(self, "direction");
    int iPIndex = getentityproperty(self,"playerindex"); //Get player index
    void iRKey;

      if (Key=="U"){ //Up Required?
        iRKey = playerkeys(iPIndex, 0, "moveup"); // "Up"
      } else if (Key=="D"){ //Down Required?
        iRKey = playerkeys(iPIndex, 0, "movedown"); // "Down"
      } else if (Key=="L"){ //Left Required?
        iRKey = playerkeys(iPIndex, 0, "moveleft"); // "Left"
      } else if (Key=="R"){ //Right Required?
        iRKey = playerkeys(iPIndex, 0, "moveright"); // "Right"
      } else if (Key=="F"){ //Forward Required?
        if (Dir == 0){ // Facing Left?
          iRKey = playerkeys(iPIndex, 0, "moveleft"); // "Left"
        } else { // Facing Right
          iRKey = playerkeys(iPIndex, 0, "moveright"); // "Right"
        }
      } else if (Key=="B"){ //Backward Required?
        if (Dir == 1){ // Facing Right?
          iRKey = playerkeys(iPIndex, 0, "moveleft"); // "Left"
        } else { // Facing Left
          iRKey = playerkeys(iPIndex, 0, "moveright"); // "Right"
        }
      } else if (Key=="J"){ //Jump Required?
        iRKey = playerkeys(iPIndex, 0, "jump"); // "Jump"
      } else if (Key=="A"){ //Attack Required?
        iRKey = playerkeys(iPIndex, 0, "attack"); // "Attack"
      } else if (Key=="A2"){ //Attack Required?
        iRKey = playerkeys(iPIndex, 0, "attack2"); // "Attack2"
      } else if (Key=="S"){ //Special Required?
        iRKey = playerkeys(iPIndex, 0, "special"); // "Special"
      }

      if (Hflag==1){ //Not holding the button case?
        iRKey = !iRKey; //Take the opposite condition
      }

      if (iRKey){
        if (Ani=="ANI_IDLE"){ // Going idle?
          setidle(self, openborconstant("ANI_IDLE")); //Be idle!
        } else {
          performattack(self, openborconstant(Ani)); //Change the animation
        }
        updateframe(self, Frame); //Change frame
      }
}

void keymove(float Vx)
{// Move hero if direction button is pressed
      void self = getlocalvar("self");
      int iPIndex = getentityproperty(self,"playerindex"); //Get player index
	float xdir = 0;

      if (playerkeys(iPIndex, 0, "moveleft")){// Left is pressed?
	  xdir = -Vx;
	} else if(playerkeys(iPIndex, 0, "moveright")){// Right is pressed?
	  xdir = Vx;
      }

	changeentityproperty(self, "velocity", xdir);
}

void spawnM(void Name, float dx, float dy, float dz)
{ // Spawn certain entity and matches its map with own's map
   void self = getlocalvar("self");
   int map = getentityproperty(self,"map");
   void Spawn;

   Spawn = spawn01(Name, dx, dy, dz);
   if(Spawn != NULL()) changeentityproperty(Spawn, "map", map);
}

//Direction
//  0 = No change
//  1 = Same direction as parent
// -1 = Opposite direction as parent
//  2 = Always right
// -2 = Always left

//BindFlag:
//  0 = No effect
//  1 = Keep same animation as target
//  2 = Also keep same frame as target
//  4 = Kill binded entity if animation doesn't match
//  5 = Keep same animation as target and kill binded entity if animation doesn't match 
//  6 = Keep same frame as target and kill binded entity if animation doesn't match 

//Example: @cmd spawnbind "Naruto_Rasengan" "ANI_FOLLOW10" 0 0 0 1 0
//Result: Binds a Rasengan on the caller, running its "Follow 10" animation.

void spawnbind(void ChildName, void ChildAnim, float OffsetX, float OffsetY, float OffsetZ, int Direction, int BindFlag, int airLimit)
{
  void self = getlocalvar("self");										//Spawnin parent entity.
  int height = getentityproperty(self, "y");

  if(!airLimit || airLimit && height <= airLimit){
    void Child = spawn01(ChildName, OffsetX, OffsetY, OffsetZ);							//Spawned child entity.
    
    if(Child == NULL()) return NULL();
    changeentityproperty(Child, "parent", self);							//Set child's parent.
    performattack(Child, openborconstant(ChildAnim));
    bindentity(Child, self, OffsetX, OffsetY, OffsetZ, Direction, BindFlag);

    return Child;
  }
}

void unbind()
{
	void self = getlocalvar("self");
	bindentity(self, NULL());
}

void tosser3(void Bomb, float dx, float dy, float dz, float Vx, float Vy, float Vz)
{// Tossing bomb with desired speed and base 0 (SIGNAL BOTTLE)
	void self 		= getlocalvar("self");
	int Direction 	= getentityproperty(self, "direction");
	int x 			= getentityproperty(self, "x");
	int y 			= getentityproperty(self, "a");
	int z 			= getentityproperty(self, "z");
	void Shot;

	if(Direction == 0){ //Is entity facing left?                  
		dx = -dx; //Reverse X direction to match facing
	}

	Shot = projectile(Bomb, x+dx, z+dz, y+dy, Direction, 0, 0, 0);
	if(Shot == NULL()) return NULL();
	tossentity(Shot, Vy, Vx, Vz);
	changeentityproperty(Shot, "speed", Vx);
	changeentityproperty(Shot, "projectile", 0); 
	changeentityproperty(Shot, "base", 0);
	changeentityproperty(Shot, "parent", self);
	return Shot;
}

void stop(void anim)
{// Stop!!
	void self = getlocalvar("self");

	changeentityproperty(self, "speed", 0);
	changeentityproperty(self, "velocity", 0, 0, 0);
  if(anim != NULL()){performattack(self, openborconstant(anim));}

}

void jump(int flag)
{//Turns jumping status
    void self = getlocalvar("self");

    if(flag == 1){
        changeentityproperty(self, "aiflag", "jumping", 1);
        changeentityproperty(self, "takeaction", "common_jump");
    }
    else
    {
        changeentityproperty(self, "aiflag", "jumping", 0);
    }
}

void setLayer(int layer)
{//Changes layer
	void self = getlocalvar("self");

	changeentityproperty(self, "setlayer", layer);
}

void spawnScreen(void name, float fX, float fY, float fZ, int dir)
{//Spawn entity at specific location relative to xPos
	void self	= getlocalvar("self");
	void vSpawn	= spawn01(name, 0, 0, 0);
	float xPos	= openborvariant("xpos");

	fX = xPos+fX; //CHANGES POSITION RELATIVE TO XPOS
	changeentityproperty(vSpawn, "position", fX, fZ, fY); //SET SPAWN LOCATION.
  changeentityproperty(vSpawn, "direction", dir); //Set direction.
}

void itemText(void text, float velocity, float duration, int font)
{
	setentityvar(getlocalvar("self"), "text", text);
  setentityvar(getlocalvar("self"), "textVel", velocity);
  setentityvar(getlocalvar("self"), "textTime", duration);
  setentityvar(getlocalvar("self"), "font", font);
}

void stunCounter(int Px, int Py, int Pz, int countLimit)
{
  void vSpawn;
  void self     = getlocalvar("self");
  int x         = getentityproperty(self, "x");
  int y         = getentityproperty(self, "y");
  int z         = getentityproperty(self, "z");
  int d         = getentityproperty(self, "direction");

  if(d == 0){Px = -Px;}

  if(getentityvar(self, "stunCount") == NULL()){
    setentityvar(self, "stunCount", 1);
  }
  
  if(getentityvar(self, "stunCount") < countLimit){
    setentityvar(self, "stunCount", getentityvar(self, "stunCount")+1);
  }
  else
  {
    clearspawnentry();
    setspawnentry("name", "stun");
    vSpawn = spawn();
    if(vSpawn != NULL()){
      changeentityproperty(vSpawn, "position", x+Px, z+Pz, y+Py);
      changeentityproperty(vSpawn, "direction", d);
      changeentityproperty(vSpawn, "parent", self);
    }
    setentityvar(self, "stunCount", 1);
    // Stun interrupts recovery and must accept hits right away.
    changeentityproperty(self, "invincible", 0);
    changeentityproperty(self, "invinctime", 0);
    changeentityproperty(self, "aiflag", "blink", 0);
    changeentityproperty(self, "animation", openborconstant("ANI_FOLLOW1"));
  }
}

void aniPEcount(int type, void ani, int pNumber, int eNumber) 
{//Animation changer with PLAYER/ENEMY count (ELEVATORS)
	void self	= getlocalvar("self");
	int pCount	= openborvariant("count_players");
	int eCount	= openborvariant("count_enemies");

	//PLAYERS AND ENEMIES "LESS THAN COUNT"
	if(type == 0){
		if(pCount <= pNumber && eCount <= eNumber){
			changeentityproperty(self, "animation", ani);
		}
	}

	//PLAYERS AND ENEMIES "MORE THAN COUNT"
	if(type == 1){
		if(pCount >= pNumber && eCount >= eNumber){
			changeentityproperty(self, "animation", ani);
		}
	}
	
	//PLAYERS "LESS THAN COUNT" AND ENEMIES "MORE THAN COUNT"
	if(type == 2){
		if(pCount <= pNumber && eCount >= eNumber){
			changeentityproperty(self, "animation", ani);
		}
	}

	//PLAYERS "MORE THAN COUNT" AND ENEMIES "LESS THAN COUNT"
	if(type == 3){
		if(pCount >= pNumber && eCount <= eNumber){
			changeentityproperty(self, "animation", ani);
		}
	}
}

void reseTime()
{//Reset game time to 99

	if(getglobalvar("gameTimer") == "on"){changeopenborvariant("game_time", 39600);}
}

void bgSpeed(void type, float speed)
{//Changes bgspeed

	changelevelproperty(type, speed);
}

void zeroWait(int levelPos)
{//Change level "Wait" to 0 to spawn next group

	changeopenborvariant("waiting", 0);
	if(levelPos != NULL()){changeopenborvariant("levelpos", levelPos);}
}

void changeType(void type)
{//Change current type
	void self = getlocalvar("self");

	changeentityproperty(self, "type", type);
}

void quake(void type, float intensity, float delay, float duration)
{//Activate the quake effect and define parameters

	//CLEAR ALL NECESSARY VARIABLES
	setglobalvar("quakeEnable", NULL());
	setglobalvar("quakeSwitch", NULL());
	changelevelproperty("quake", 0);
	changeopenborvariant("gfx_y_offset_adj", 0);

	//APPLY THE NEW VALUES
	setglobalvar("quakeType", type);
	setglobalvar("quakeIntensity", intensity);
	setglobalvar("quakeDelay", delay);
	setglobalvar("quakeDuration", duration);
	setglobalvar("quakeEnable", openborvariant("elapsed_time"));
}

void runSplash()
{
  if(openborvariant("current_branch") == "temple11" && get_level_property(NULL(),openborconstant("LEVEL_PROPERTY_NAME")) != "data/levels/temple11B-midboss.txt"){
    spawnStrongSplash(getlocalvar("self"));
  }
}
// Gold boss ultras: protect the complete animation, including its first warning frame.
// Save and restore existing invulnerability/grab state, even if the animation is interrupted.
void goldUltraHold(void actor)
{
    int until = openborvariant("elapsed_time") + openborvariant("game_speed");
    int saved = getentityvar(actor, "goldUltraInvUntil");
    if(saved > until)until = saved;
    changeentityproperty(actor, "invincible", 1);
    changeentityproperty(actor, "invinctime", until);
    changeentityproperty(actor, "nograb", 1);
}

void goldUltraBegin()
{
    void actor = getlocalvar("self");
    if(!getentityvar(actor, "goldUltraGuard")){
        setentityvar(actor, "goldUltraInv", getentityproperty(actor, "invincible"));
        setentityvar(actor, "goldUltraInvUntil", getentityproperty(actor, "invinctime"));
        setentityvar(actor, "goldUltraNoGrab", getentityproperty(actor, "nograb"));
    }
    setentityvar(actor, "goldUltraGuard", 1);
    setentityvar(actor, "goldUltraAnim", getentityproperty(actor, "animationID"));
    goldUltraHold(actor);
}

void goldUltraRefresh(void actor)
{
    if(!getentityvar(actor, "goldUltraGuard"))return;
    if(!getentityproperty(actor, "dead") &&
       getentityproperty(actor, "animationID") == getentityvar(actor, "goldUltraAnim")){
        goldUltraHold(actor);
    }else{
        int until = getentityvar(actor, "goldUltraInvUntil");
        int inv = getentityvar(actor, "goldUltraInv");
        if(until > 0 && until <= openborvariant("elapsed_time")){
            until = 0;
            inv = 0;
        }
        changeentityproperty(actor, "invincible", inv);
        changeentityproperty(actor, "invinctime", until);
        changeentityproperty(actor, "nograb", getentityvar(actor, "goldUltraNoGrab"));
        setentityvar(actor, "goldUltraGuard", NULL());
        setentityvar(actor, "goldUltraAnim", NULL());
        setentityvar(actor, "goldUltraInv", NULL());
        setentityvar(actor, "goldUltraInvUntil", NULL());
        setentityvar(actor, "goldUltraNoGrab", NULL());
    }
}

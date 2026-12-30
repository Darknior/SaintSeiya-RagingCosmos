#import "data/scripts/library/ground_blood.c"
#import "data/scripts/library/safe_expire.c"
#import "data/scripts/updatelevel/temple11_water.c"

int isRepeatFallDust(void dust)
{
    // OpenBOR 7735 SPAWN_TYPE_DUST_FALL. The engine does not assign an owner.
    if(getentityproperty(dust, "spawntype") != 6) return 0;

    float x = getentityproperty(dust, "x");
    float z = getentityproperty(dust, "z");
    float a = getentityproperty(dust, "y");
    int direction = getentityproperty(dust, "direction");
    int i;
    int count = openborvariant("ent_max");

    for(i = 0; i < count; i++){
        void fighter = getentity(i);
        if(!fighter) continue;

        int type = getentityproperty(fighter, "type");
        if(type != openborconstant("TYPE_PLAYER") && type != openborconstant("TYPE_ENEMY") &&
           type != openborconstant("TYPE_NPC")) continue;

        // This runs before the engine changes the fighter's velocity for the bounce.
        if(getentityproperty(fighter, "tossv") >= -1 ||
           getentityproperty(fighter, "aiflag", "falling") ||
           getentityproperty(fighter, "x") != x || getentityproperty(fighter, "z") != z ||
           getentityproperty(fighter, "y") != a || getentityproperty(fighter, "direction") != direction) continue;

        if(getentityvar(fighter, "fall_dust_shown")) return 1;
        setentityvar(fighter, "fall_dust_shown", 1);
        spawnRandomGroundBlood(fighter);
        return 0;
    }
    return 0;
}

void main()
{
	void self	= getlocalvar("self");
    if(isRepeatFallDust(self)){
        changeentityproperty(self, "position", -10000);
        expireEntity(self);
        return;
    }
	void branch	= openborvariant("current_branch");
	void name	= getentityproperty(self, "defaultname");
    if(name == "bomber_fall_dust"){
        // setlayer is relative to hole_z. Keep the impact coordinates intact.
        int impactZ = getentityproperty(self, "z");
        int layer = impactZ - openborvariant("hole_z") + 6;
        changeentityproperty(self, "setlayer", layer);
    }
	
	//WORKS ONLY IN THE BRANCHES BELOW
	if(branch == "temple11" && get_level_property(NULL(),openborconstant("LEVEL_PROPERTY_NAME")) != "data/levels/temple11B-midboss.txt"){

		//THESE ENTITIES WILL BE ERASED COMPLETELY
		if(	name == "dash_dust"		||
			name == "dash_dustB"	||
			name == "kick_dust"		||
			name == "jump_dust"		||
			name == "round_dust"	){
			expireEntity(self);
		}

		//THESE ENTITIES WILL BE ERASED BUT REPLACED WITH SPLASH ENTITY
		if(	name == "round_dustB"	||
			name == "fall_dust" ||
			name == "bomber_fall_dust" ||
			name == "wrestler_fall_dust"		){
			expireEntity(self);
			spawnStrongSplash(self);
		}
	}
}
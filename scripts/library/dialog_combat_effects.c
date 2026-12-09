#ifndef RAGING_DIALOG_COMBAT_EFFECTS
#define RAGING_DIALOG_COMBAT_EFFECTS 1

#import "data/scripts/library/safe_expire.c"

int isDialogueCombatEffect(void effect)
{
    int type = getentityproperty(effect, "type");
    if(type == openborconstant("TYPE_PLAYER") || type == openborconstant("TYPE_ENEMY") ||
       type == openborconstant("TYPE_NPC") || type == openborconstant("TYPE_OBSTACLE") ||
       type == openborconstant("TYPE_ITEM") || type == openborconstant("TYPE_TEXTBOX")) return 0;

    void name = getentityproperty(effect, "defaultname");
    // Blood pools placed by a dialogue, including the Lion finale, are scenery.
    if(name == "blood_ground_big" || name == "blood_ground_medium" || name == "blood_ground_small") return 0;
    if(getentityproperty(effect, "projectile")) return 1;

    if(name == "sanctuary_arrow" || name == "sanctuary_catapult_rock" ||
       name == "sanctuary_bomb" || name == "bomber_impact_fire" ||
       name == "wrestler_fall_dust" || name == "bomber_fall_dust" || name == "cant" ||
       name == "seiyaS" || name == "shiryuS" || name == "hyogaS" ||
       name == "ikkiS" || name == "shunS") return 1;

    void path = getentityproperty(effect, "path");
    if(path == NULL() || path == "") return 0;
    int stringType = openborconstant("VT_STR");
    return typeof(strinfirst(path, "/special/")) == stringType ||
           typeof(strinfirst(path, "/misc/flash/")) == stringType ||
           typeof(strinfirst(path, "/misc/dust/")) == stringType ||
           typeof(strinfirst(path, "/misc/stun/")) == stringType ||
           typeof(strinfirst(path, "/misc/shock/")) == stringType ||
           typeof(strinfirst(path, "/misc/blood/")) == stringType;
}

void clearDialogueCombatEffects()
{
    if(!openborvariant("in_level") || !openborvariant("textbox") || openborvariant("game_paused")) return;

    int i;
    for(i = 0; i < openborvariant("ent_max"); i++){
        void effect = getentity(i);
        if(effect == NULL() || !getentityproperty(effect, "exists")) continue;
        // Dialogue can freeze a character before the silver hit tint expires.
        if(getentityvar(effect, "silverTime") != NULL()){
            setentityvar(effect, "silverTime", NULL());
            changedrawmethod(effect, "tintmode", 0);
            changedrawmethod(effect, "tintcolor", 0);
        }

        if(!isDialogueCombatEffect(effect)) continue;

        // Hide now, then expire before the next native attack or draw pass.
        changeentityproperty(effect, "z", -999);
        changedrawmethod(effect, "enabled", 1);
        changedrawmethod(effect, "scalex", 0);
        expireEntity(effect);
    }
}

#endif

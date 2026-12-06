#import "data/scripts/main_commands.c"

void main()
{
    int player = getlocalvar("player");
    // Match the native press/release dispatch used without held-key callbacks.
    if(!getplayerproperty(player,"newkeys") && !getplayerproperty(0,"releasekeys"))return;
    void fighter = getlocalvar("self");
    if(getentityvar(fighter, "libra_sword_equipped") == 1 && !getglobalvar("line1")){
        int animation = getentityproperty(fighter, "animationID");
        if(playerkeys(player, 1, "attack") &&
           (animation == openborconstant("ANI_IDLE") || animation == openborconstant("ANI_IDLE2") ||
            animation == openborconstant("ANI_WALK") ||
            animation == openborconstant("ANI_WALK2") || animation == openborconstant("ANI_RUN") ||
            animation == openborconstant("ANI_UP") || animation == openborconstant("ANI_DOWN"))){
            changeentityproperty(fighter, "velocity", 0, 0, 0);
            performattack(fighter, openborconstant("ANI_FOLLOW2"), 0);
            return;
        }
    }
	super(openborconstant("ANI_FREESPECIAL2"));
	upper(openborconstant("ANI_FREESPECIAL5"));
	ultra(openborconstant("ANI_FREESPECIAL6"));
	downAttack(openborconstant("ANI_FREESPECIAL9"));
}
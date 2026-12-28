#import "data/scripts/main_commands.c"

void main()
{
    int player = getlocalvar("player");
    void actor=getplayerproperty(player,"entity");
    if(actor!=NULL() && getentityvar(actor,"trialInputOnly"))return;
    // Match the native press/release dispatch used without held-key callbacks.
    if(!getplayerproperty(player,"newkeys") && !getplayerproperty(0,"releasekeys"))return;
	super(openborconstant("ANI_FREESPECIAL2"));
	upper(openborconstant("ANI_FREESPECIAL5"));
	ultra(openborconstant("ANI_FREESPECIAL6"));
	downAttack(openborconstant("ANI_FREESPECIAL9"));
}
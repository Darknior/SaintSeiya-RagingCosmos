#import "data/scripts/native_localization_catalog.c"
#import "data/scripts/library/dialog_panel.c"
#import "data/scripts/library/live_entity.c"
void main()
{
    void self = getlocalvar("self");
    if(getglobalvar("mu_dialog_owner") != self || dialoguePanelPaused())return;
    int animation = getentityproperty(self, "animationid");
    void key = "combo";
    if(animation==openborconstant("ANI_FOLLOW1"))key="down";
    if(animation==openborconstant("ANI_FOLLOW2"))key="up";
    if(animation==openborconstant("ANI_FOLLOW3"))key="special";
    if(animation==openborconstant("ANI_FOLLOW4"))key="dash";
    if(animation==openborconstant("ANI_FOLLOW5"))key="charge";
    if(animation==openborconstant("ANI_FOLLOW6"))key="throw";
    if(animation==openborconstant("ANI_FOLLOW7"))key="uppercut";
    if(animation==openborconstant("ANI_FOLLOW8"))key="ultra";
    if(animation==openborconstant("ANI_FOLLOW9"))key="end";
    if(animation==openborconstant("ANI_FOLLOW10"))key="jump";
    if(key == "end"){
        drawDialoguePanel("mu:" + key, "mu_tutorial", 0, 0, "mu-" + key, "", "", "", "");
        return;
    }

    void trainee = getentityvar(self, "mu_training_enemy");
    if(trainee != NULL()){
        trainee = liveEntity(trainee);
        if(trainee == NULL() || getentityproperty(trainee, "health") <= 0 ||
            getentityproperty(trainee, "dead"))return;
    }

    int now = openborvariant("elapsed_time");
    int end = getentityvar(self, "dialog_paged_end");
    if(end != NULL() && now >= end){
        if(now < end + 3 * openborvariant("game_speed"))return;
        setentityvar(self, "dialog_paged_text", NULL());
    }
    drawDialoguePanel("mu:" + key, "mu_tutorial", 0, -1, "mu-" + key, "", "", "", "");
}

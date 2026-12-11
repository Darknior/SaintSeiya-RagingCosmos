#import "data/scripts/gold_boss_test_damage.c"
#import "data/scripts/library/dialog_scroll.c"
#import "data/scripts/library/dialog_combat_effects.c"
#import "data/scripts/library/dialog_players.c"

void main()
{//
    scrollDialogueLayers();
    idlePlayersAtDialogueStart(openborvariant("textbox"));
    clearDialogueCombatEffects();
    if(openborvariant("in_menuscreen")==1 || openborvariant("in_titlescreen")){
      setglobalvar("F1", NULL());
      setglobalvar("F2", NULL());
      setglobalvar("F3", NULL());
      setglobalvar("F4", NULL());
      setglobalvar("Kalah1", NULL());
      setglobalvar("Kalah2", NULL());
      setglobalvar("Kalah3", NULL());
      setglobalvar("Noma", NULL());

      setglobalvar("C1", 0);

    } else if(openborvariant("in_level")==1){
      boostGoldBossTestDamage();
      int K1 = getglobalvar("Kalah1");
      int K2 = getglobalvar("Kalah2");
      int K3 = getglobalvar("Kalah3");

//      drawstring(100,100,8, K1);
//      drawstring(100,120,9, K2);
//      drawstring(100,140,3, K3);
    }
}

void oncreate()
{
    setindexedvar(1, 0);

    void Loading1; void Loading2; void Loading3; void Loading4; void Loading5; 
    
    Loading1 = loadsprite("data/sprites/loading/loading_temple1.png");
    Loading2 = loadsprite("data/sprites/loading/loading_temple1.png");
    Loading3 = loadsprite("data/sprites/loading/loading_temple1.png");
    Loading4 = loadsprite("data/sprites/loading/loading_temple1.png");
    Loading5 = loadsprite("data/sprites/loading/loading_temple1.png");

    setglobalvar("Loading1", Loading1);
    setglobalvar("Loading2", Loading2);
    setglobalvar("Loading3", Loading3);
    setglobalvar("Loading4", Loading4);
    setglobalvar("Loading5", Loading5);
}

void ondestroy(){
    void Loading1 = getglobalvar("Loading1");
    void Loading2 = getglobalvar("Loading2");
    void Loading3 = getglobalvar("Loading3");
    void Loading4 = getglobalvar("Loading4");
    void Loading5 = getglobalvar("Loading5");

    if(typeof(Loading1) == openborconstant("VT_PTR") && Loading1 != NULL())free(Loading1);
    if(typeof(Loading2) == openborconstant("VT_PTR") && Loading2 != NULL())free(Loading2);
    if(typeof(Loading3) == openborconstant("VT_PTR") && Loading3 != NULL())free(Loading3);
    if(typeof(Loading4) == openborconstant("VT_PTR") && Loading4 != NULL())free(Loading4);
    if(typeof(Loading5) == openborconstant("VT_PTR") && Loading5 != NULL())free(Loading5);

    setglobalvar("Loading1", NULL());
    setglobalvar("Loading2", NULL());
    setglobalvar("Loading3", NULL());
    setglobalvar("Loading4", NULL());
    setglobalvar("Loading5", NULL());
}
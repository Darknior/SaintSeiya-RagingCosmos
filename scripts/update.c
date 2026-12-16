#import "data/scripts/gold_boss_test_damage.c"
#import "data/scripts/library/dialog_scroll.c"
#import "data/scripts/library/dialog_combat_effects.c"
#import "data/scripts/library/dialog_players.c"

void setSpecialSceneryDepth(void category, int count, int covered)
{
    int index;
    for(index = 0; index < count; index++){
        void key = "special_scenery_" + category + index;
        if(covered){
            setlocalvar(key,getlayerproperty(category,index,"z"));
            // Keep scenery above the floor and below every constellation layer.
            changelayerproperty(category,index,"z",openborvariant("hole_z")-1);
        }else{
            void depth = getlocalvar(key);
            if(depth != NULL())changelayerproperty(category,index,"z",depth);
            setlocalvar(key,NULL());
        }
    }
}

void updateSpecialScenery()
{
    if(!openborvariant("in_level")){
        setglobalvar("special_covers_scenery",NULL());
        setlocalvar("special_scenery_level",NULL());
        return;
    }
    void levelName = get_level_property(NULL(),openborconstant("LEVEL_PROPERTY_NAME"));
    if(levelName != getlocalvar("special_scenery_level")){
        setlocalvar("special_scenery_level",levelName);
        setglobalvar("special_covers_scenery",NULL());
    }

    int covered = 0;
    int index;
    for(index = 0; index < openborvariant("ent_max"); index++){
        void actor = getentity(index);
        if(actor == NULL() || !getentityproperty(actor,"exists"))continue;
        if(getentityproperty(actor,"type") != openborconstant("TYPE_PANEL"))continue;
        void model = getentityproperty(actor,"defaultname");
        if(model == "seiya_constellation" || model == "shiryu_constellation" ||
           model == "hyoga_constellation" || model == "shun_constellation" ||
           model == "ikki_constellation" || model == "aldebaran_constellation" ||
           model == "gemini_constellation" || model == "deathmask_constellation" ||
           model == "aiolia_constellation" || model == "shaka_constellation" ||
           model == "milo_constellation" || model == "shura_constellation" ||
           model == "camus_constellation" || model == "aphrodite_constellation" ||
           model == "shaka_constellationA" || model == "shaka_constellationB" ||
           model == "gemini_dimension_back"){
            covered = 1;
            break;
        }
    }
    if(covered == (getglobalvar("special_covers_scenery") != NULL()))return;

    setSpecialSceneryDepth("fglayer",get_level_property(NULL(),openborconstant("LEVEL_PROPERTY_LAYER_FOREGROUND_COUNT")),covered);
    setSpecialSceneryDepth("frontpanel",get_level_property(NULL(),openborconstant("LEVEL_PROPERTY_LAYER_FRONTPANEL_COUNT")),covered);
    if(covered)setglobalvar("special_covers_scenery",1);
    else setglobalvar("special_covers_scenery",NULL());
}

void main()
{//
    updateSpecialScenery();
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
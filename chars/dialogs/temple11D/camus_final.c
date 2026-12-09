#import "data/scripts/dialogs/animation.c"
#import "data/scripts/library/live_entity.c"
#import "data/scripts/library/dialog_positions.c"

void spawnCamusSceneActor(void model, void source)
{
    if(source == NULL()) return NULL();

    float z = getentityproperty(source, "z");
    if(getentityvar(source, "dialog_hidden") == 1){
        z = getentityvar(source, "dialog_saved_z");
    }

    clearspawnentry();
    setspawnentry("name", model);
    void actor = spawn();
    if(actor != NULL()){
        changeentityproperty(actor, "position", getentityproperty(source, "x"), z, getentityproperty(source, "base"));
        changeentityproperty(actor, "direction", getentityproperty(source, "direction"));
    }
    return actor;
}

void stageCamusFinal()
{
    void timeline = getlocalvar("self");
    void camus = NULL();
    void player = NULL();
    int i;

    for(i = 0; i < openborvariant("ent_max"); i++){
        void fighter = getentity(i);
        if(fighter == NULL() || !getentityproperty(fighter, "exists")) continue;
        if(getentityproperty(fighter, "defaultname") == "camus"){
            camus = fighter;
            break;
        }
    }

    for(i = 0; i < openborvariant("maxplayers"); i++){
        void fighter = liveEntity(getplayerproperty(i, "entity"));
        if(fighter == NULL() || getentityproperty(fighter, "dead")) continue;
        if(player == NULL()) player = fighter;
        if(getentityproperty(fighter, "defaultname") == "hyoga"){
            player = fighter;
            break;
        }
    }

    void camusActor = spawnCamusSceneActor("camus_final_actor", camus);
    void hyogaActor = spawnCamusSceneActor("hyoga_idle", player);
    if(camusActor != NULL() && hyogaActor != NULL()){
        int hyogaFacesRight = getentityproperty(camusActor, "x") >= getentityproperty(hyogaActor, "x");
        changeentityproperty(hyogaActor, "direction", hyogaFacesRight);
        changeentityproperty(camusActor, "direction", 1 - hyogaFacesRight);
    }
    setentityvar(timeline, "camus_final_actor", camusActor);
    setentityvar(timeline, "hyoga_final_actor", hyogaActor);
    dialogPositions(1);
}

void prepareCamusAurora()
{
    void camus = liveEntity(getentityvar(getlocalvar("self"), "camus_final_actor"));
    if(camus != NULL()) changeentityproperty(camus, "animation", openborconstant("ANI_FOLLOW1"));
}

void tintCamusFinalActor(void actor)
{
    if(actor == NULL()) return;
    changedrawmethod(actor, "enabled", 1);
    changedrawmethod(actor, "tintmode", 1);
    changedrawmethod(actor, "tintcolor", rgbcolor(82, 155, 199));
}

void stageCamusFinalReturn()
{
    void timeline = getlocalvar("self");
    void camus = liveEntity(getentityvar(timeline, "camus_final_actor"));
    void hyoga = liveEntity(getentityvar(timeline, "hyoga_final_actor"));

    if(camus != NULL()){
        changeentityproperty(camus, "animation", openborconstant("ANI_IDLE"));
        tintCamusFinalActor(camus);
    }
    if(hyoga != NULL()){
        void fall = spawnCamusSceneActor("hyoga_final_fall", hyoga);
        if(fall != NULL()){
            changeentityproperty(fall, "animation", openborconstant("ANI_FOLLOW1"));
            tintCamusFinalActor(fall);
            setentityvar(timeline, "hyoga_final_actor", fall);
            changeentityproperty(hyoga, "z", -999);
            changeentityproperty(hyoga, "lifespancountdown", -1);
        }
    }
}

void startCamusFinalDialogue()
{
    void timeline = getlocalvar("self");
    void dialogue = spawnDialog("dialog_camus3", 200, 100);
    if(dialogue == NULL()) return;

    setentityvar(dialogue, "camus_final_actor", getentityvar(timeline, "camus_final_actor"));
    setentityvar(dialogue, "hyoga_final_actor", getentityvar(timeline, "hyoga_final_actor"));
}

void collapseCamusFinal()
{
    void camus = liveEntity(getentityvar(getlocalvar("self"), "camus_final_actor"));
    if(camus != NULL()) changeentityproperty(camus, "animation", openborconstant("ANI_FOLLOW2"));
}

void collapseHyogaFinal()
{
    void hyoga = liveEntity(getentityvar(getlocalvar("self"), "hyoga_final_actor"));
    if(hyoga != NULL()) changeentityproperty(hyoga, "animation", openborconstant("ANI_IDLE"));
}

void playCamusOpeningVideo()
{
    if(getglobalvar("ui_lang") == 1){
        if(playwebm("data/bgs/temple11D-boss/scene1-vf.webm", 1) != 0) return;
    }
    playwebm("data/bgs/temple11D-boss/scene1.webm", 1);
}

void playCamusDuelVideo()
{
    if(getglobalvar("ui_lang") == 1){
        if(playwebm("data/bgs/temple11D-boss/scene2-vf.webm", 0) != 0) return;
    }
    if(playwebm("data/bgs/temple11D-boss/scene2-fr.webm", 0) != 0) return;
    if(playwebm("data/bgs/temple11D-boss/scene2-hq.webm", 0) != 0) return;
    playwebm("data/bgs/temple11D-boss/scene2.webm", 0);
}

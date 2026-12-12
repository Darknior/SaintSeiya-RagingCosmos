#import "data/scripts/library/live_entity.c"
#import "data/scripts/library/safe_expire.c"

void showCinematicGfxActor(void key, void model, int frame, float x, float z, float altitude, int scale)
{
    void actor=liveEntity(getlocalvar(key));
    if(actor==NULL()){
        clearspawnentry();
        setspawnentry("name",model);
        actor=spawn();
        if(actor==NULL())return;
        setlocalvar(key,actor);
        changeentityproperty(actor,"direction",1);
    }
    changeentityproperty(actor,"position",x,z,altitude);
    if(getentityproperty(actor,"animpos")!=frame)updateframe(actor,frame);
    if(scale!=256 || getentityvar(actor,"cine_scaled")){
        changedrawmethod(actor,"enabled",1);
        changedrawmethod(actor,"scalex",scale);
        changedrawmethod(actor,"scaley",scale);
        setentityvar(actor,"cine_scaled",scale!=256);
    }
}

void hideCinematicGfxActor(void key)
{
    void handle=getlocalvar(key);
    if(handle==NULL())return;
    void actor=liveEntity(handle);
    if(actor!=NULL()){
        changeentityproperty(actor,"z",-999);
        expireEntity(actor);
    }
    setlocalvar(key,NULL());
}


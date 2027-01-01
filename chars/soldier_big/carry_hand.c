// The carried fighter is in front of the torso but behind the near hand.
void main()
{
    void guard=getlocalvar("self");
    if(getentityproperty(guard,"animationID")!=openborconstant("ANI_THROW"))return;
    int frame=getentityproperty(guard,"animpos");
    if(frame<1 || frame>9)return;
    void hero=getentityproperty(guard,"link");
    if(hero==NULL() || getentityproperty(hero,"animationID")!=openborconstant("ANI_FOLLOW49"))return;

    int flip=!getentityproperty(guard,"direction");
    int z=trunc(getentityproperty(guard,"z"));
    int x=trunc(getentityproperty(guard,"x")-openborvariant("xpos"))+openborvariant("gfx_x_offset");
    int y=trunc(z-getentityproperty(guard,"a")-openborvariant("ypos"))+openborvariant("gfx_y_offset");
    void sprite=getentityproperty(guard,"sprite");
    int left=flip ? x+22 : x-56;
    changedrawmethod(NULL(),"reset",1);
    changedrawmethod(NULL(),"enabled",1);
    changedrawmethod(NULL(),"table",getentityproperty(guard,"colourmap"));
    changedrawmethod(NULL(),"flipx",flip);
    changedrawmethod(NULL(),"clip",left,y-145,34,19);
    drawsprite(sprite,x,y,z+4);
    // The wrist is narrower than the palm. Keep the hair behind the hero.
    left=flip ? x+33 : x-56;
    changedrawmethod(NULL(),"clip",left,y-126,23,26);
    drawsprite(sprite,x,y,z+4);
    changedrawmethod(NULL(),"reset",1);
}

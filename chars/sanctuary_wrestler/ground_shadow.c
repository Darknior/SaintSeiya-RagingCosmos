void drawShadowPatch(int x,int y,int radius,int layer,int color)
{
    drawbox(x-radius+12,y-5,2*radius-24,2,layer,color,6);
    drawbox(x-radius+5,y-3,2*radius-10,2,layer,color,6);
    drawbox(x-radius,y-1,2*radius,3,layer,color,6);
    drawbox(x-radius+6,y+2,2*radius-12,2,layer,color,6);
    drawbox(x-radius+14,y+4,2*radius-28,1,layer,color,6);
}

void main()
{
    void wrestler = getlocalvar("self");
    int animation = getentityproperty(wrestler,"animationID");
    int first = -1;
    if(animation == openborconstant("ANI_FALL"))first = 3;
    if(animation == openborconstant("ANI_FALL8"))first = 3;
    if(animation == openborconstant("ANI_FALL9"))first = 3;
    if(animation == openborconstant("ANI_DIE"))first = 2;
    if(animation == openborconstant("ANI_FALL20"))first = 3;
    if(animation == openborconstant("ANI_FALL15"))first = 3;
    if(animation == openborconstant("ANI_FALL30"))first = 3;
    if(first < 0 || getentityproperty(wrestler,"animpos") < first)return;

    int direction = 1;
    if(!getentityproperty(wrestler,"direction"))direction = -1;
    int x = getentityproperty(wrestler,"x") - openborvariant("xpos");
    int floor = getentityproperty(wrestler,"z") - openborvariant("ypos") -
                getentityproperty(wrestler,"base");
    int layer = getentityproperty(wrestler,"z") - 3;
    int color = rgbcolor(19,12,8);

    // The torso and boots sit at different heights in the prone sprite.
    drawShadowPatch(x - 35*direction,floor - 5,45,layer,color);
    drawShadowPatch(x + 38*direction,floor - 11,38,layer,color);
}

// Native set indices in levels.txt: tutorial, story, prologue and the six E trials.
int usesBronzeSelection()
{
    int id=openborvariant("current_set");
    return id<=2 || id==4 || id==14 || id==23 || id==30 || id==35 || id==43;
}

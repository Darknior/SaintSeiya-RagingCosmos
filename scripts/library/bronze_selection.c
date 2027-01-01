// Native set indices in levels.txt: tutorial, story, prologue and the six E trials.
int usesBronzeSelection()
{
    int id=openborvariant("current_set");
    return id<=2 || id==4 || id==15 || id==24 || id==31 || id==36 || id==44;
}

#import "data/scripts/native_localization_catalog.c"
#ifndef NATIVE_LOCALIZATION_RUNTIME
#define NATIVE_LOCALIZATION_RUNTIME 1
void localizationCachedSprite(void path,void mask)
{
    void sprite=getglobalvar("loc:"+path);
    if(sprite==NULL()){
        if(mask==NULL())sprite=loadsprite(path);
        else sprite=loadsprite(path,mask);
        if(sprite==NULL())return NULL();
        setglobalvar("loc:"+path,sprite);
        int count=getglobalvar("loc_count");if(count==NULL())count=0;
        setglobalvar("loc_sprite_"+count,sprite);setglobalvar("loc_path_"+count,path);setglobalvar("loc_count",count+1);
    }
    return sprite;
}

void localizationSprite(void path,int x,int y,int layer)
{
    void sprite=localizationCachedSprite(path,NULL());
    if(sprite!=NULL())drawsprite(sprite,x,y,layer);
}
void localizationRelease()
{
    void dialogueCanvas=getglobalvar("dialog_text_canvas");
    if(dialogueCanvas!=NULL())free(dialogueCanvas);
    setglobalvar("dialog_text_canvas",NULL());
    int i;int count=getglobalvar("loc_count");if(count==NULL())count=0;
    for(i=0;i<count;i++){
        void sprite=getglobalvar("loc_sprite_"+i);void path=getglobalvar("loc_path_"+i);
        if(sprite!=NULL())free(sprite);setglobalvar("loc:"+path,NULL());setglobalvar("loc_sprite_"+i,NULL());setglobalvar("loc_path_"+i,NULL());
    }
    setglobalvar("loc_count",0);
}
void localizationCopy(void from,void name)
{
    int source=openfilestream(from,0);if(source<0)return;
    int dest=createfilestream();int i;int lines=0;
    if(name=="menu.txt")lines=14;else lines=nativeTranslationLines();
    // Files have no blank lines; a fixed line count avoids EOF ambiguity.
    for(i=0;i<lines;i++){
        filestreamappend(dest,getfilestreamline(source),2);filestreamappend(dest,"\n",2);filestreamnextline(source);
    }
    savefilestream(dest,name,"translation/");closefilestream(source);closefilestream(dest);
}
void localizationExport()
{
    int lang=getglobalvar("ui_lang");if(lang==NULL())lang=0;
    if(getglobalvar("loc_exported")==lang+1)return;
    localizationCopy("data/translations/native/"+locCode(lang)+"/translation.txt","translation.txt");
    localizationCopy("data/translations/native/"+locCode(lang)+"/menu.txt","menu.txt");
    setglobalvar("loc_exported",lang+1);
}
void localizedTextFrame(int x,int y,int width,int height,int layer)
{
    drawbox(x,y,width,height,layer,rgbcolor(0,0,0),6);
    localizedTextBorder(x,y,width,height,layer);
}

void localizedTextBorder(int x,int y,int width,int height,int layer)
{
    int edge=rgbcolor(255,255,255);
    drawbox(x-1,y-1,width+2,1,layer,edge,0);
    drawbox(x-1,y+height,width+2,1,layer,edge,0);
    drawbox(x-1,y,1,height,layer,edge,0);
    drawbox(x+width,y,1,height,layer,edge,0);
}
void localizedPrepareParagraph(void key)
{
    int lang=getglobalvar("ui_lang");if(lang==NULL())lang=0;
    if(getglobalvar("loc_paragraph_key")!=key || getglobalvar("loc_paragraph_lang")!=lang+1){
        int i;for(i=0;i<7;i++)setglobalvar("loc_line_"+i,nativeParagraphLine(key,i));
        setglobalvar("loc_paragraph_width",nativeParagraphMetric(key,0));
        setglobalvar("loc_paragraph_lines",nativeParagraphMetric(key,1));
        setglobalvar("loc_paragraph_key",key);setglobalvar("loc_paragraph_lang",lang+1);
    }
}
int localizedParagraphWidth(void key){localizedPrepareParagraph(key);return getglobalvar("loc_paragraph_width");}
int localizedParagraphLines(void key){localizedPrepareParagraph(key);return getglobalvar("loc_paragraph_lines");}
void localizedParagraph(void key,int x,int y,int layer)
{
    localizedPrepareParagraph(key);
    int i;for(i=0;i<getglobalvar("loc_paragraph_lines");i++){
        void text=getglobalvar("loc_line_"+i);if(text!="")drawstring(x,y+i*18,5,text,layer);
    }
}
int localizedDialog(void a,void b,void c,void d,int x,int y,int layer)
{
    if(a==NULL())a="";if(b==NULL())b="";if(c==NULL())c="";if(d==NULL())d="";
    int page=nativeDialogPage(a,b,c,d);if(page<0)return 0;
    localizedParagraph("dialog:"+page,x,y,layer);
    return 1;
}
// Text uses the same MBS glyph encoding as nativeText.
void localizeObstacleLabel(void model)
{
    int lang=getglobalvar("ui_lang");
    if(model=="coffre_taureau"){
        if(lang==1)return "Coffre";
        if(lang==2)return "Cofre";
        if(lang==3)return "Cofre";
        if(lang==4)return "„‰†Ü";
        if(lang==5)return "€ª€È€Â€¹€È€¿";
        if(lang==6)return "„‰†Ü";
        return "Chest";
    }
    if(model=="amphore_taureau"){
        if(lang==1)return "Amphore";
        if(lang==2)return "€†nfora";
        if(lang==3)return "Vaso";
        if(lang==4)return "ƒâ†ô";
        if(lang==5)return "€š€Á€É€Ã€Å€µ";
        if(lang==6)return "ƒâ†ô";
        return "Amphora";
    }
    if(model=="barrel"){
        if(lang==1)return "Tonneau";
        if(lang==2)return "Barril";
        if(lang==3)return "Barril";
        if(lang==4)return "…óƒ¼";
        if(lang==5)return "€›€Ã€Ì€¿€µ";
        if(lang==6)return "…óƒ¼";
        return "Barrel";
    }
    if(model=="roc2c0" || model=="roc2c1"){
        if(lang==1)return "Rocher";
        if(lang==2)return "Roca";
        if(lang==3)return "Rocha";
        return "Rock";
    }
    if(model=="colonne_taureau" || model=="colonne_2c"){
        if(lang==1)return "Colonne";
        if(lang==2)return "Columna";
        if(lang==3)return "Coluna";
        if(lang==4)return "‡˜ƒÒ";
        if(lang==5)return "€£€Ã€À€Ã€Â€Â€µ";
        if(lang==6)return "‡˜ƒÒ";
        return "Column";
    }
    if(model=="statue_taureau" || model=="hoplite2c" || model=="venus2c"){
        if(lang==1)return "Statue";
        if(lang==2)return "Estatua";
        if(lang==3)return "Est€‰tua";
        if(lang==4)return "‰Õ‚¾";
        if(lang==5)return "€ª€Ç€µ€Ç€È€Ô";
        if(lang==6)return "‡˜‚¾";
        return "Statue";
    }
    if(model=="socle_taureau"){
        if(lang==1)return "Socle";
        if(lang==2)return "Pedestal";
        if(lang==3)return "Pedestal";
        if(lang==4)return "„»„À";
        if(lang==5)return "€¨€Ã€Æ€Ç€µ€Á€º€Â€Ç";
        if(lang==6)return "ƒ˜„À";
        return "Pedestal";
    }
    return NULL();
}
void localizeFighterLabels()
{
    int i;for(i=0;i<openborvariant("ent_max");i++){
        void entity=getentity(i);
        if(entity==NULL() || !getentityproperty(entity,"exists"))continue;
        int type=getentityproperty(entity,"type");
        if(type==openborconstant("TYPE_OBSTACLE")){
            void objectModel=getentityproperty(entity,"defaultname");
            if(getentityproperty(entity,"name")==objectModel){
                void label=localizeObstacleLabel(objectModel);
                if(label!=NULL())changeentityproperty(entity,"name",label);
            }
            continue;
        }
        if(type!=openborconstant("TYPE_ENEMY") && type!=openborconstant("TYPE_PLAYER") && type!=openborconstant("TYPE_NPC"))continue;
        void model=getentityproperty(entity,"defaultname");
        void current=getentityproperty(entity,"name");
        if(getentityvar(entity,"loc_named")==1 && getentityvar(entity,"loc_model")==model && getentityvar(entity,"loc_display")==current)continue;
        if(getentityproperty(entity,"name")==model){void label=nativeSoldierLabel(model);if(label!=NULL())changeentityproperty(entity,"name",label);}
        changeentityproperty(entity,"name",nativeDisplayName(getentityproperty(entity,"name")));
        setentityvar(entity,"loc_named",1);setentityvar(entity,"loc_model",model);setentityvar(entity,"loc_display",getentityproperty(entity,"name"));
    }
}
#endif

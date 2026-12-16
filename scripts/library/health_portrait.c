int drawHealthPortrait(void player, void model, int health, int maxHealth, int x, int y, int layer, int replaceNative)
{
    if(getentityproperty(player, "defaultname") != model || maxHealth <= 0) return 0;
    if(!replaceNative && (health <= 0 || health * 2 >= maxHealth)) return 0;

    int inPain = getentityproperty(player, "aiflag", "inpain") & 1;

    int getting = getentityproperty(player, "aiflag", "getting");
    void icon = "icon1";
    if(health <= 0){
        icon = "icon-critical";
    }else if(health * 2 < maxHealth){
        icon = "icon-injured";
        if(health * 5 < maxHealth) icon = "icon-critical";
        if(inPain) icon = icon + "-pain";
        else if(getting) icon = icon + "-get";
    }else if(inPain){
        icon = "iconpain";
    }else if(getting){
        icon = "iconget";
    }

    void key = model + "Portrait-" + icon;
    void portrait = getglobalvar(key);
    if(portrait == NULL()){
        portrait = loadsprite("data/chars/" + model + "/palettes/" + icon + ".png");
        setglobalvar(key, portrait);
    }
    if(portrait == NULL()) return 0;
    drawsprite(portrait, x, y, layer);
    return 1;
}

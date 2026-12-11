void main()
{
    void scene = getlocalvar("self");
    void start = getentityvar(scene, "libra_finisher_start");
    if(start == NULL()) return;

    int now = openborvariant("elapsed_time");
    int rate = openborvariant("game_speed");
    void reveal = getentityvar(scene, "libra_finisher_reveal");
    int darkness = (now - start) * 100 / rate / 7;
    if(reveal != NULL()) darkness = 4 - (now - reveal) * 100 / rate / 5;
    if(darkness <= 0) return;

    int black = rgbcolor(0, 0, 0);
    int w = openborvariant("hresolution");
    int h = openborvariant("vresolution");
    int z = 100000010;
    if(darkness >= 4){
        drawbox(0, 0, w, h, z, black, 0);
        return;
    }

    int pass;
    for(pass = 0; pass < darkness; pass++){
        drawbox(0, 0, w, h, z + pass, black, 6);
    }
}

#import "data/scripts/library/ground_pebbles.c"
#import "data/bgs/temple1/grass/render.c"

void main()
{
    if(openborvariant("game_paused")) return;

    drawAriesGrass();

    int top = openborvariant("PLAYER_MIN_Z") + 2;
    int bottom = openborvariant("PLAYER_MAX_Z") - 11;
    drawGroundPebbles(openborvariant("elapsed_time"), top, bottom, 60, "data/bgs/temple1/ground-pebbles", rgbcolor(35, 49, 82));
}

void ondestroy()
{
    freeGroundPebbles();
    freeAriesGrass();
}

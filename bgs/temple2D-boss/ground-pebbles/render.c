#import "data/scripts/library/ground_pebbles.c"

void main()
{
    if(openborvariant("game_paused")) return;

    int top = openborvariant("PLAYER_MIN_Z") + 2;
    int bottom = openborvariant("PLAYER_MAX_Z") - 11;
    drawGroundPebbles(openborvariant("elapsed_time"), top, bottom, 60, "data/bgs/temple2D-boss/ground-pebbles", rgbcolor(33, 65, 68));
}

void ondestroy()
{
    freeGroundPebbles();
}

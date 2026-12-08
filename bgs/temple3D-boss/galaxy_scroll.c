#import "data/bgs/temple3D-boss/floor-crosses/render.c"

void main()
{
    // Prepare the next render even when a textbox freezes entity animation.
    if(openborvariant("game_paused")) return;

    int now = openborvariant("elapsed_time");
    void start = getlocalvar("galaxy_scroll_start");
    if(start == NULL() || start > now){
        start = now;
        setlocalvar("galaxy_scroll_start", start);
    }

    drawFloorCrosses(now - start);

    // Keep an entire tile on the left so the renderer always fills the viewport.
    int width = 1200;
    int distance = trunc((now - start) * 15.6 / openborvariant("game_speed"));
    changelayerproperty("bglayer", 0, "xoffset", (distance % width) - width);
}

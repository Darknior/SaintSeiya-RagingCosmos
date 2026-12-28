#import "data/bgs/temple2A-road/road-slide.c"
#import "data/scripts/updatelevel/main.c"

void main()
{
    slidePlayersAlongRoad();
    slideEnemiesAlongRoad();
	//cycleSprite("layer_type", "first_frame", "last_frame", "delay");
	cycleSprite("fglayer", 1, 8, 12);
}
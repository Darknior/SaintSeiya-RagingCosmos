#import "data/scripts/dialogs/animation.c"
#import "data/bgs/temple6D-boss/storm/rain.c"

void playShakaVideo(int scene, int noSkip)
{
    void suffix = ".webm";
    if(getglobalvar("ui_lang") == 1) suffix = "-vf.webm";
    stopVirgoRain();
    playwebm("data/bgs/temple6D-boss/scene" + scene + suffix, noSkip);
}

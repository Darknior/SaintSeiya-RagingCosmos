#import "data/scripts/dialogs/animation.c"

void playAioliaVideo(int scene, int noSkip)
{
    void suffix = "-en.webm";
    if(getglobalvar("ui_lang") == 1) suffix = "-vf.webm";
    playwebm("data/bgs/temple5D-boss/scene" + scene + suffix, noSkip);
}

#import "data/scripts/dialogs/animation.c"
#import "data/scripts/native_localization_catalog.c"

void playAioliaVideo(int scene, int noSkip)
{
    void path = "data/bgs/temple5D-boss/scene" + scene;
    if(getglobalvar("ui_lang") == 1){
        if(getglobalvar("ui_vf_subtitles") == 1){
            if(playwebm(path + "-vf-st.webm", noSkip) != 0) return;
        }
        if(playwebm(path + "-vf.webm", noSkip) != 0) return;
    }else{
        void language = locCode(getglobalvar("ui_lang"));
        if(playwebm(path + "-" + language + ".webm", noSkip) != 0) return;
    }
    playwebm(path + ".webm", noSkip);
}

#import "data/bgs/temple6D-boss/scene-actor.c"

void drawShakaAftermath(int active)
{
    if(active){
        showTemple6SceneActor("temple6_armor", "temple6_scene_armor", 0, 636, 417);
        showTemple6SceneActor("temple6_shun", "temple6_scene_shun", 0, 553, 427);
    }else{
        hideTemple6SceneActor("temple6_armor");
        hideTemple6SceneActor("temple6_shun");
    }
}

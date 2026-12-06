void animateDialogueLoop(void entity, int count, int delay)
{
    if(!openborvariant("textbox")){
        setentityvar(entity, "dialog_loop_tick", NULL());
        return;
    }
    if(openborvariant("game_paused")) return;

    int now = openborvariant("elapsed_time");
    void last = getentityvar(entity, "dialog_loop_tick");
    if(last == NULL() || last > now){
        setentityvar(entity, "dialog_loop_tick", now);
        return;
    }

    int frameTicks = trunc(openborvariant("game_speed") * delay / 100.0);
    int steps = trunc((now - last) / frameTicks);
    if(steps < 1) return;

    int frame = (getentityproperty(entity, "animpos") + steps) % count;
    updateframe(entity, frame);
    setentityvar(entity, "dialog_loop_tick", last + steps * frameTicks);
}

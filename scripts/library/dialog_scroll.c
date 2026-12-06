void shiftDialogueLayerOffsets(void type, int count, float oldX, float oldZ, float newX, float newZ, float oldTravel, float newTravel)
{
    int layer;
    for(layer = 0; layer < count; layer++){
        float speed = getlayerproperty(type, layer, "bgspeedratio");
        if(!speed){
            // Repeating fog can be animated only by the native wave clock.
            // Keep it drifting while that clock is stopped by the textbox.
            if(getlayerproperty(type, layer, "watermode") == 1 &&
               getlayerproperty(type, layer, "xrepeat") < 0){
                float drift = getlayerproperty(type, layer, "wavespeed") * 0.6;
                int pixels = trunc(oldTravel * drift) - trunc(newTravel * drift);
                if(pixels){
                    changelayerproperty(type, layer, "xoffset",
                        getlayerproperty(type, layer, "xoffset") + pixels);
                }
            }
            continue;
        }

        float ratio;
        int previous;
        int current;
        if(newX != oldX){
            ratio = speed * (1 - getlayerproperty(type, layer, "xratio"));
            previous = trunc(oldX * ratio);
            current = trunc(newX * ratio);
            if(previous != current){
                changelayerproperty(type, layer, "xoffset",
                    getlayerproperty(type, layer, "xoffset") + previous - current);
            }
        }
        if(newZ != oldZ){
            ratio = speed * (1 - getlayerproperty(type, layer, "zratio"));
            previous = trunc(oldZ * ratio);
            current = trunc(newZ * ratio);
            if(previous != current){
                changelayerproperty(type, layer, "zoffset",
                    getlayerproperty(type, layer, "zoffset") + previous - current);
            }
        }
    }
}

void scrollDialogueLayers()
{
    // Native textboxes stop background travel as well as gameplay.
    // Apply just the missing parallax displacement to the layer offsets.
    if(!openborvariant("in_level") || !openborvariant("textbox")){
        setlocalvar("dialog_scroll_tick", NULL());
        setlocalvar("dialog_scroll_x", 0.0);
        setlocalvar("dialog_scroll_z", 0.0);
        setlocalvar("dialog_scroll_travel", 0.0);
        return;
    }

    int now = openborvariant("elapsed_time");
    void last = getlocalvar("dialog_scroll_tick");
    setlocalvar("dialog_scroll_tick", now);
    if(last == NULL() || now <= last || now - last > 100 || openborvariant("game_paused")) return;

    float speedX = get_level_property(NULL(), openborconstant("LEVEL_PROPERTY_AUTO_SCROLL_X"));
    float speedZ = get_level_property(NULL(), openborconstant("LEVEL_PROPERTY_AUTO_SCROLL_Y"));

    float oldX = getlocalvar("dialog_scroll_x");
    float oldZ = getlocalvar("dialog_scroll_z");
    float ticks = (now - last) * (4.0 / 30.0);
    float oldTravel = getlocalvar("dialog_scroll_travel");
    float newTravel = oldTravel + ticks;
    setlocalvar("dialog_scroll_travel", newTravel);
    float newX = oldX + ticks * speedX;
    float newZ = oldZ + ticks * speedZ;
    setlocalvar("dialog_scroll_x", newX);
    setlocalvar("dialog_scroll_z", newZ);

    if(get_level_property(NULL(), openborconstant("LEVEL_PROPERTY_LAYER_BACKGROUND_DEFAULT_HANDLE"))){
        shiftDialogueLayerOffsets("background", 1, oldX, oldZ, newX, newZ, oldTravel, newTravel);
    }
    shiftDialogueLayerOffsets("bglayer", get_level_property(NULL(), openborconstant("LEVEL_PROPERTY_LAYER_BACKGROUND_COUNT")), oldX, oldZ, newX, newZ, oldTravel, newTravel);
    shiftDialogueLayerOffsets("fglayer", get_level_property(NULL(), openborconstant("LEVEL_PROPERTY_LAYER_FOREGROUND_COUNT")), oldX, oldZ, newX, newZ, oldTravel, newTravel);
    shiftDialogueLayerOffsets("generic", get_level_property(NULL(), openborconstant("LEVEL_PROPERTY_LAYER_GENERIC_COUNT")), oldX, oldZ, newX, newZ, oldTravel, newTravel);
    shiftDialogueLayerOffsets("frontpanel", get_level_property(NULL(), openborconstant("LEVEL_PROPERTY_LAYER_FRONTPANEL_COUNT")), oldX, oldZ, newX, newZ, oldTravel, newTravel);
    shiftDialogueLayerOffsets("water", get_level_property(NULL(), openborconstant("LEVEL_PROPERTY_LAYER_WATER_COUNT")), oldX, oldZ, newX, newZ, oldTravel, newTravel);
}

// Blend phases shift the indexed cloud artwork by quarter-pixel steps.
void scrollRoadCloudLayer(void type, int first, float position)
{
    int quarter = trunc(position * 4.0);
    int pixel = trunc(quarter / 4.0);
    int phase = quarter % 4;
    int index;
    for(index = 0; index < 4; index++){
        changelayerproperty(type, first + index, "enabled", index == phase);
    }
    changelayerproperty(type, first + phase, "xoffset", -(pixel % 900));
}

void scrollRoadClouds()
{
    int now = openborvariant("elapsed_time");
    if(getlocalvar("road_cloud_start") == NULL()){
        setlocalvar("road_cloud_start", now);
    }
    float travel = (now - getlocalvar("road_cloud_start")) * 4.0 / 30.0;
    float camera = openborvariant("xpos");
    scrollRoadCloudLayer("bglayer", 0, (camera + travel * 0.35) * 0.25);
    scrollRoadCloudLayer("generic", 0, (camera + travel * 0.78) * 0.38);
}

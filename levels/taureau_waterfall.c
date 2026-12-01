void main()
{
    int i;
    int windframe = (openborvariant("elapsed_time") / 12) % 15;
    int frame = (openborvariant("elapsed_time") / 7) % 15;
    for(i = 0; i < 15; i++)
    {
        changelayerproperty("fglayer", i, "enabled", i == frame);
    }
    for(i = 0; i < 15; i++)
    {
        changelayerproperty("fglayer", 16 + i, "enabled", i == windframe);
    }
    for(i = 0; i < 15; i++)
    {
        changelayerproperty("bglayer", 2 + i, "enabled", i == windframe);
    }
    for(i = 0; i < 15; i++)
    {
        changelayerproperty("fglayer", 31 + i, "enabled", i == windframe);
    }
}

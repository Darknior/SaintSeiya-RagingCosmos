void main()
{
    void self = getlocalvar("self");
    void item = NULL();
    void reward;
    int roll = rand()%100;
    if(roll < 0) { roll = roll + 100; }
    if(roll < 10) { item = "apple"; }
    else if(roll < 20) { item = "grape"; }
    else if(roll < 30) { item = "bananaff"; }
    else if(roll < 55) { item = "cosmos-stars"; }
    else if(roll < 70) { item = "coincd"; }
    else if(roll < 80) { item = "helmet"; }
    else if(roll < 85) { item = "time"; }
    else if(roll < 90) { item = "1up-bronze"; }
    if(item != NULL()) {
        clearspawnentry();
        setspawnentry("name", item);
        reward = spawn();
        if(reward != NULL()) {
            changeentityproperty(reward, "position", getentityproperty(self,"x"), getentityproperty(self,"z") + 12, 30);
            changeentityproperty(reward, "direction", getentityproperty(self,"direction"));
            tossentity(reward, 1, 0, 0);
        }
    }
}

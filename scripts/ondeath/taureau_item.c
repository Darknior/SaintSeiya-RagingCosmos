void main()
{
    void self = getlocalvar("self");
    void item = NULL();
    void reward;
    int roll = rand()%100;
    if(roll < 0) { roll = roll + 100; }
    if(roll < 5) { item = "apple"; }
    else if(roll < 10) { item = "grape"; }
    else if(roll < 15) { item = "cerejacc"; }
    else if(roll < 20) { item = "laranjaff"; }
    else if(roll < 25) { item = "bananaff"; }
    else if(roll < 45) { item = "cosmos-stars"; }
    else if(roll < 60) { item = "coincd"; }
    else if(roll < 67) { item = "helmet"; }
    else if(roll < 70) { item = "colarcd"; }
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

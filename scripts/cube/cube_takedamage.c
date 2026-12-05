void main()
{
    void self = getlocalvar("self");
    void attacker = getlocalvar("attacker");
    if(getlocalvar("attacktype") == openborconstant("ATK_TIMEOVER"))return;
    if(typeof(attacker) != openborconstant("VT_PTR") || attacker == NULL()){
        if(getentityproperty(self, "health") <= 0)changeentityproperty(self, "health", 1);
        return;
    }

    if(getentityvar(attacker, "libra_sword_equipped") == 1 &&
       getentityproperty(attacker, "animationID") == openborconstant("ANI_FOLLOW2")){
        changeentityproperty(self, "health", 0);
        return;
    }

    int maxHealth = getentityproperty(self, "maxhealth");
    int health = getentityproperty(self, "health");
    void lastHealth = getentityvar(self, "cube_health_after_hit");
    if(lastHealth == NULL())lastHealth = maxHealth;
    int damage = lastHealth - health;
    if(damage <= 0)return;

    void side = "damageLeft";
    if(getentityproperty(attacker, "x") > getentityproperty(self, "x"))side = "damageRight";
    int total = getentityvar(self, side);
    if(total == NULL())total = 0;
    int available = maxHealth / 2 - total;
    if(damage > available)damage = available;
    if(damage < 0)damage = 0;
    setentityvar(self, side, total + damage);

    health = lastHealth - damage;
    if(health < 1)health = 1;
    changeentityproperty(self, "health", health);
    setentityvar(self, "cube_health_after_hit", health);
}

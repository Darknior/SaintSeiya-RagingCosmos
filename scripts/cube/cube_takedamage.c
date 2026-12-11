void main()
{
    void self = getlocalvar("self");
    void attacker = getlocalvar("attacker");
    if(getlocalvar("attacktype") == openborconstant("ATK_TIMEOVER"))return;
    if(getentityvar(self, "libra_finish_impact") == 1){
        changeentityproperty(self, "health", 0);
        return;
    }
    if(getentityvar(self, "libra_finish_pending") == 1){
        changeentityproperty(self, "health", 1);
        return;
    }
    if(typeof(attacker) != openborconstant("VT_PTR") || attacker == NULL()){
        if(getentityproperty(self, "health") <= 0)changeentityproperty(self, "health", 1);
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
    if(health == 1){
        clearspawnentry();
        setspawnentry("name", "libra_shiryu_finisher");
        void scene = spawn();
        if(scene == NULL()){
            changeentityproperty(self, "health", 0);
            return;
        }

        setentityvar(self, "libra_finish_pending", 1);
        setentityvar(scene, "libra_coffin", self);
        setentityvar(scene, "libra_finisher_start", openborvariant("elapsed_time"));
        setglobalvar("lockButton", 1);
    }
}

// Temporary damage boost for the standalone Gold Saint boss tests.
void boostGoldBossTestDamage()
{
    if(openborvariant("current_set") < 2)return;

    void branch = openborvariant("current_branch");
    if(branch != "temple1" && branch != "temple2boss" &&
       branch != "temple3boss" && branch != "temple4boss" &&
       branch != "temple5boss" && branch != "temple6boss" &&
       branch != "temple8BOSS" && branch != "temple10BOSS" &&
       branch != "temple11BOSS" && branch != "temple12BOSS" &&
       branch != "temple13BOSS")return;

    int playerIndex;
    for(playerIndex = 0; playerIndex < openborvariant("maxplayers"); playerIndex++){
        void fighter = getplayerproperty(playerIndex, "entity");
        if(typeof(fighter) != openborconstant("VT_PTR"))continue;
        if(fighter == NULL())continue;
        if(!getentityproperty(fighter, "exists"))continue;
        if(getentityvar(fighter, "gold_boss_test_damage"))continue;

        int attackType;
        for(attackType = 0; attackType < openborvariant("maxattacktypes"); attackType++){
            changeentityproperty(fighter, "offense", attackType, 6);
        }
        setentityvar(fighter, "gold_boss_test_damage", 1);
    }
}

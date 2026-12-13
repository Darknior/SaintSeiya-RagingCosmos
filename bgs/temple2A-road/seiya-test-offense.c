void setSeiyaRoadOffense(int multiplier)
{
    int playerIndex;
    for(playerIndex = 0; playerIndex < openborvariant("maxplayers"); playerIndex++){
        void fighter = getplayerproperty(playerIndex, "entity");
        if(typeof(fighter) != openborconstant("VT_PTR"))continue;
        if(fighter == NULL())continue;
        if(getentityproperty(fighter, "defaultname") != "seiya")continue;

        int boosted = getentityvar(fighter, "temple2a_seiya_offense") == 1;
        if(boosted == (multiplier == 10))continue;

        int attackType;
        for(attackType = 0; attackType < openborvariant("maxattacktypes"); attackType++){
            changeentityproperty(fighter, "offense", attackType, multiplier);
        }
        setentityvar(fighter, "temple2a_seiya_offense", multiplier == 10);
    }
}

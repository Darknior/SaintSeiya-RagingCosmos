#import "data/scripts/library/spawn.h"

void taureauBonus()
{
    int roll = rand()%100;
    if(roll < 0){ roll = -roll; }
    if(roll < 5){ spawn01("apple", 0, 30, 12); }
    else if(roll < 10){ spawn01("grape", 0, 30, 12); }
    else if(roll < 15){ spawn01("cerejacc", 0, 30, 12); }
    else if(roll < 20){ spawn01("laranjaff", 0, 30, 12); }
    else if(roll < 25){ spawn01("bananaff", 0, 30, 12); }
    else if(roll < 45){ spawn01("cosmos-stars", 0, 30, 12); }
    else if(roll < 60){ spawn01("coincd", 0, 30, 12); }
    else if(roll < 67){ spawn01("helmet", 0, 30, 12); }
    else if(roll < 70){ spawn01("colarcd", 0, 30, 12); }
}

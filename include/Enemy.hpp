#ifndef ENEMY_HPP
#define ENEMY_HPP

#include <string>

struct Enemy {
    std::string name;
    int hp = 1;
    int maxHp = 1;
    int rollBonus = 0;   // Added to the enemy's attack roll.
    int damageDie = 4;   // Die used for damage: 4 or 6.
};

// Each function builds a fresh enemy with full HP.
Enemy makeShambler();
Enemy makeGraveSlime();
Enemy makeSarvas();

#endif

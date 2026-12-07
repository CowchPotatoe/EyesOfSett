#include "Enemy.hpp"

// Sarvas has less HP than the original design so one hero can beat him.
const int kSarvasHp = 18;

Enemy makeShambler() {
    Enemy enemy;
    enemy.name = "Shambler";
    enemy.hp = 1;
    enemy.maxHp = 1;
    enemy.rollBonus = 1;
    enemy.damageDie = 4;
    return enemy;
}

Enemy makeGraveSlime() {
    Enemy enemy;
    enemy.name = "Grave Slime";
    enemy.hp = 5;
    enemy.maxHp = 5;
    enemy.rollBonus = 3;
    enemy.damageDie = 4;
    return enemy;
}

Enemy makeSarvas() {
    Enemy enemy;
    enemy.name = "Sarvas";
    enemy.hp = kSarvasHp;
    enemy.maxHp = kSarvasHp;
    enemy.rollBonus = 2;
    enemy.damageDie = 6;
    return enemy;
}

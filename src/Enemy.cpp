#include "Enemy.hpp"

// Shamblers are fragile undead; any successful sword hit can defeat one.
Enemy makeShambler() {
    Enemy enemy;
    enemy.name = "Shambler";
    enemy.kind = EnemyKind::Shambler;
    enemy.hp = 1;
    enemy.maxHp = 1;
    enemy.rollBonus = 1;
    enemy.damageDie = 4;
    return enemy;
}

// A Grave Slime is kept at half a HEART for this short solo adventure.
Enemy makeGraveSlime() {
    Enemy enemy;
    enemy.name = "Grave Slime";
    enemy.kind = EnemyKind::GraveSlime;
    enemy.hp = 5;
    enemy.maxHp = 5;
    enemy.rollBonus = 3;
    enemy.damageDie = 4;
    return enemy;
}

// Sarvas is scaled to two HEARTS because this version is designed for one hero.
Enemy makeSarvas(int hp) {
    Enemy enemy;
    enemy.name = "Sarvas the Ageless";
    enemy.kind = EnemyKind::Sarvas;
    enemy.hp = hp;
    enemy.maxHp = hp;
    enemy.rollBonus = 2;
    enemy.damageDie = 6;
    return enemy;
}

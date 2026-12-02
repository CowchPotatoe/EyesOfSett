#include "Enemy.hpp"

Enemy makeShambler() {
    Enemy enemy;
    enemy.name = "Shambler";
    enemy.kind = EnemyKind::Shambler;
    enemy.hp = 1;
    enemy.maxHp = 1;
    enemy.rollBonus = 1;
    return enemy;
}

Enemy makeGraveSlime() {
    Enemy enemy;
    enemy.name = "Grave Slime";
    enemy.kind = EnemyKind::GraveSlime;
    enemy.hp = 10;
    enemy.maxHp = 10;
    enemy.rollBonus = 3;
    return enemy;
}

Enemy makeSarvas(int hp) {
    Enemy enemy;
    enemy.name = "Sarvas the Ageless";
    enemy.kind = EnemyKind::Sarvas;
    enemy.hp = hp;
    enemy.maxHp = hp;
    enemy.rollBonus = 3;
    return enemy;
}

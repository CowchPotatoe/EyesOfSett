#ifndef ENEMY_HPP
#define ENEMY_HPP

#include <string>

enum class EnemyKind { Shambler, GraveSlime, Sarvas };

struct Enemy {
    std::string name;
    EnemyKind kind = EnemyKind::Shambler;
    int hp = 1;
    int maxHp = 1;
    int rollBonus = 0;
    int damageDie = 4;
};

Enemy makeShambler();
Enemy makeGraveSlime();
// The short solo version uses 18 HP for the final boss.
Enemy makeSarvas(int hp = 18);

#endif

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
    int defense = 0;
    int stunRounds = 0;
    int provokedPlayer = -1; // Player index challenged by the Provoker ability.
    bool alive = true;
};

Enemy makeShambler();
Enemy makeGraveSlime();
Enemy makeSarvas(int hp = 40);

#endif

#include "Combat.hpp"

#include "CharacterTypes.hpp"
#include "Dice.hpp"
#include "Enemy.hpp"
#include "GameUtils.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// Enemies never hit for more than this, so the solo fight stays fair.
const int kEnemyMaxDamage = 2;

// How high the attack total must be to hit.
const int kEnemyTarget = 10;
const int kSarvasTarget = 12;

// A natural 20 always hits and a natural 1 always misses.
bool isHit(int die, int total, int target) {
    return die == 20 || (die != 1 && total >= target);
}

// A D20 roll with the weapon's stat and the Type bonus added.
struct AttackRoll {
    int die;
    int modifier;
    int total;
};

AttackRoll rollAttack(const Player& player) {
    AttackRoll roll;
    roll.die = rollD20();
    roll.modifier = getStat(player, attackStatFor(player)) + typeInfo(player.type).attackBonus;
    roll.total = roll.die + roll.modifier;
    return roll;
}

int countLiving(const std::vector<Enemy>& enemies) {
    int count = 0;
    for (const Enemy& enemy : enemies) {
        if (enemy.hp > 0) {
            ++count;
        }
    }
    return count;
}

// The next enemy still alive, starting at startAt. Returns -1 if all are dead.
int nextLivingIndex(const std::vector<Enemy>& enemies, int startAt) {
    const int count = static_cast<int>(enemies.size());
    for (int offset = 0; offset < count; ++offset) {
        const int index = (startAt + offset) % count;
        if (enemies[index].hp > 0) {
            return index;
        }
    }
    return -1;
}

// The hero swings the weapon at one enemy.
void playerAttack(Player& player, Enemy& enemy) {
    const TypeInfo& info = typeInfo(player.type);
    const Stat stat = attackStatFor(player);
    const AttackRoll roll = rollAttack(player);

    std::cout << "\nYou attack the " << enemy.name << " with your " << info.weaponName << ".\n"
              << "D20: " << roll.die << " + " << statShortName(stat) << ": " << roll.modifier
              << " = " << roll.total << " (Target " << kEnemyTarget << ")\n";

    if (!isHit(roll.die, roll.total, kEnemyTarget)) {
        std::cout << "Your attack misses.\n";
        return;
    }

    int damage = rollWeaponDamage(player);
    if (roll.die == 20) {
        damage += rollD12();
        std::cout << "Critical hit! Ultimate Effort adds a D12.\n";
    }

    enemy.hp -= damage;
    std::cout << "You deal " << damage << " damage.\n";
    if (enemy.hp <= 0) {
        std::cout << "The " << enemy.name << " is defeated!\n";
    } else {
        std::cout << enemy.name << " has " << enemy.hp << " HP left.\n";
    }
}

// An enemy attacks the hero.
void enemyAttack(Player& player, const Enemy& enemy) {
    const int die = rollD20();
    const int total = die + enemy.rollBonus;
    const int defenseTarget = 10 + getDefense(player);

    std::cout << "\nThe " << enemy.name << " attacks!\n"
              << "D20: " << die << " + " << enemy.rollBonus
              << " = " << total << " (Defense target " << defenseTarget << ")\n";

    if (isHit(die, total, defenseTarget)) {
        const int rolled = (enemy.damageDie == 6) ? rollD6() : rollD4();
        const int damage = std::min(rolled, kEnemyMaxDamage);
        player.hp = std::max(0, player.hp - damage);
        std::cout << "You take " << damage << " damage.\n";
    } else {
        std::cout << "The attack misses you.\n";
    }

    std::cout << "Your HP: " << player.hp << "/" << player.maxHp << "\n";
}

// The hero's turn. Each living enemy has its own line in the menu.
// Returns false if the hero has been defeated.
bool playerTurn(Player& player, std::vector<Enemy>& enemies) {
    std::vector<std::string> options;
    std::vector<int> enemyIndexes;

    for (int i = 0; i < static_cast<int>(enemies.size()); ++i) {
        if (enemies[i].hp > 0) {
            options.push_back("Attack " + enemies[i].name + " (" +
                              std::to_string(enemies[i].hp) + " HP)");
            enemyIndexes.push_back(i);
        }
    }

    const int choice = readGameChoice("Choose: ", options, player, true);
    if (choice == -1) {
        return player.hp > 0;
    }

    playerAttack(player, enemies[enemyIndexes[choice - 1]]);
    return player.hp > 0;
}

// The hero attacks Sarvas. Offering blood adds Ultimate Effort.
void attackSarvas(Player& player, Enemy& sarvas) {
    const Stat stat = attackStatFor(player);
    const AttackRoll roll = rollAttack(player);

    std::cout << "\nYou attack Sarvas. D20: " << roll.die << " + " << statShortName(stat)
              << ": " << roll.modifier << " = " << roll.total
              << " (Target " << kSarvasTarget << ")\n";

    if (!isHit(roll.die, roll.total, kSarvasTarget)) {
        std::cout << "Your attack misses.\n";
        return;
    }

    int damage = rollWeaponDamage(player);
    if (roll.die == 20 || player.offeredBlood) {
        damage += rollD12();
        std::cout << "Ultimate Effort!\n";
    }

    sarvas.hp -= damage;
    std::cout << "You deal " << damage << " damage to Sarvas.\n";
}

bool fightEnemies(Player& player, int shamblerCount, int slimeCount) {
    std::vector<Enemy> enemies;
    for (int i = 0; i < shamblerCount; ++i) {
        enemies.push_back(makeShambler());
    }
    for (int i = 0; i < slimeCount; ++i) {
        enemies.push_back(makeGraveSlime());
    }

    if (enemies.empty()) {
        return true;
    }

    // Number the enemies so the menu can tell them apart.
    for (int i = 0; i < static_cast<int>(enemies.size()); ++i) {
        enemies[i].name += " " + std::to_string(i + 1);
    }

    std::cout << "\nThe monsters close in!\n";
    int nextAttacker = 0;

    while (countLiving(enemies) > 0 && player.hp > 0) {
        if (!playerTurn(player, enemies)) {
            break;
        }

        // Take turns in order, so the same enemy does not always strike first.
        const int attacker = nextLivingIndex(enemies, nextAttacker);
        if (attacker >= 0 && player.hp > 0) {
            enemyAttack(player, enemies[attacker]);
            nextAttacker = (attacker + 1) % static_cast<int>(enemies.size());
        }
    }

    if (player.hp <= 0) {
        std::cout << "\nYou collapse as the creatures close around you.\n";
        return false;
    }

    std::cout << "\nThe room falls silent. All enemies are defeated.\n";
    return true;
}

bool fightSarvas(Player& player) {
    Enemy sarvas = makeSarvas();
    std::cout << "\nSarvas the Ageless rises from the tomb!\n";

    int round = 1;
    while (sarvas.hp > 0 && player.hp > 0) {
        std::cout << "\n---------- ROUND " << round << " ----------\n"
                  << "Sarvas HP: " << sarvas.hp << "/" << sarvas.maxHp << "\n";

        // Using a bandage uses up this round.
        const std::vector<std::string> actions = {"Attack Sarvas"};
        if (readGameChoice("Choose: ", actions, player, true) != -1) {
            attackSarvas(player, sarvas);
        }

        // Sarvas strikes once per round while he is still standing.
        if (sarvas.hp > 0 && player.hp > 0) {
            enemyAttack(player, sarvas);
        }
        ++round;
    }

    return player.hp > 0 && sarvas.hp <= 0;
}

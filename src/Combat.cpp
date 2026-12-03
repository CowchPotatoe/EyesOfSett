#include "Combat.hpp"

#include "Dice.hpp"
#include "Enemy.hpp"
#include "GameUtils.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

namespace {

// Count enemies that still have HP remaining.
int livingEnemyCount(const std::vector<Enemy>& enemies) {
    int count = 0;
    for (const Enemy& enemy : enemies) {
        if (enemy.hp > 0) ++count;
    }
    return count;
}

// Convert the visible target number into its position in the enemy vector.
int selectedEnemyIndex(const std::vector<Enemy>& enemies, int selection) {
    int visibleNumber = 0;
    for (int i = 0; i < static_cast<int>(enemies.size()); ++i) {
        if (enemies[i].hp > 0 && ++visibleNumber == selection) {
            return i;
        }
    }
    return -1;
}

// Return a menu label for each living enemy so the player can choose a target.
std::vector<std::string> enemyTargetOptions(const std::vector<Enemy>& enemies) {
    std::vector<std::string> options;
    for (const Enemy& enemy : enemies) {
        if (enemy.hp > 0) {
            options.push_back(enemy.name + " (" + std::to_string(enemy.hp) + " HP)");
        }
    }
    return options;
}

// Resolve one sword attack. A natural 20 adds Ultimate Effort (D12).
void playerAttack(Player& player, Enemy& enemy, int target) {
    const int die = rollD20();
    const int strength = getStat(player, Stat::Strength);
    const int total = die + strength;

    std::cout << "\nYou attack the " << enemy.name << " with your sword.\n"
              << "D20: " << die << " + STR: " << strength
              << " = " << total << " (Target " << target << ")\n";

    // Natural 1 always misses; a natural 20 always hits.
    if (die == 1 || (die != 20 && total < target)) {
        std::cout << "Your attack misses.\n";
        return;
    }

    // A sword uses D6 Weapon Effort plus the character's Weapon/Tools points.
    int damage = rollD6() + player.weaponsToolsEffort;
    if (die == 20) {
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

// Only one enemy attacks in each round, keeping the solo adventure manageable.
void enemyAttack(Player& player, const Enemy& enemy) {
    const int die = rollD20();
    const int total = die + enemy.rollBonus;
    const int defenseTarget = 10 + getDefense(player);

    std::cout << "\nThe " << enemy.name << " attacks!\n"
              << "D20: " << die << " + " << enemy.rollBonus
              << " = " << total << " (Defense target " << defenseTarget << ")\n";

    if (die == 20 || (die != 1 && total >= defenseTarget)) {
        const int rolledDamage = (enemy.damageDie == 6) ? rollD6() : rollD4();
        const int damage = std::min(rolledDamage, 2);
        player.hp = std::max(0, player.hp - damage);
        std::cout << "You take " << damage << " damage.\n";
    } else {
        std::cout << "The attack misses you.\n";
    }

    std::cout << "Your HP: " << player.hp << "/" << player.maxHp << "\n";
}

// Pick the next living enemy so the same monster does not always attack first.
int nextAttackerIndex(const std::vector<Enemy>& enemies, int startAt) {
    if (enemies.empty()) return -1;

    for (int offset = 0; offset < static_cast<int>(enemies.size()); ++offset) {
        const int index = (startAt + offset) % static_cast<int>(enemies.size());
        if (enemies[index].hp > 0) return index;
    }
    return -1;
}

// Give the hero one turn: attack an enemy or use a bandage.
bool playerTurn(Player& player, std::vector<Enemy>& enemies) {
    // The Inventory screen handles bandages. Using one consumes this combat turn.
    const std::vector<std::string> actions = {"Attack"};
    const int action = readGameChoice("Choose: ", actions, player, true);

    if (action == -1) {
        return player.hp > 0;
    }

    std::cout << "\nEnemies remaining:\n";
    const std::vector<std::string> targets = enemyTargetOptions(enemies);
    const int target = readGameChoice("Choose an enemy: ", targets, player);
    const int index = selectedEnemyIndex(enemies, target);
    if (index >= 0) {
        playerAttack(player, enemies[index], 10);
    }

    return player.hp > 0;
}

} // namespace

// Fight the requested number of Shamblers and Grave Slimes.
// One surviving enemy attacks after each player turn, rotating between enemies.
bool fightEnemies(Player& player, int shamblerCount, int slimeCount) {
    std::vector<Enemy> enemies;
    for (int i = 0; i < shamblerCount; ++i) enemies.push_back(makeShambler());
    for (int i = 0; i < slimeCount; ++i) enemies.push_back(makeGraveSlime());

    if (enemies.empty()) return true;

    std::cout << "\nThe monsters close in!\n";
    int nextEnemy = 0;

    while (livingEnemyCount(enemies) > 0 && player.hp > 0) {
        if (!playerTurn(player, enemies)) break;

        // Rotate the enemy taking a turn so different creatures get a chance to act.
        const int attacker = nextAttackerIndex(enemies, nextEnemy);
        if (attacker >= 0 && player.hp > 0) {
            enemyAttack(player, enemies[attacker]);
            nextEnemy = (attacker + 1) % static_cast<int>(enemies.size());
        }
    }

    if (player.hp <= 0) {
        std::cout << "\nYou collapse as the creatures close around you.\n";
        return false;
    }

    std::cout << "\nThe room falls silent. All enemies are defeated.\n";
    return true;
}

// Final battle. Sarvas has more HP than a Shambler, but only one attack per round.
bool fightSarvas(Player& player) {
    Enemy sarvas = makeSarvas(18);
    std::cout << "\nSarvas the Ageless rises from the tomb!\n";

    int round = 1;
    while (sarvas.hp > 0 && player.hp > 0) {
        std::cout << "\n---------- ROUND " << round << " ----------\n"
                  << "Sarvas HP: " << sarvas.hp << "/" << sarvas.maxHp << "\n";

        // Using a bandage from Inventory spends the player's action this round.
        const std::vector<std::string> actions = {"Attack Sarvas"};
        const int action = readGameChoice("Choose: ", actions, player, true);
        if (action != -1) {
            const int die = rollD20();
            const int strength = getStat(player, Stat::Strength);
            const int total = die + strength;

            std::cout << "\nYou attack Sarvas. D20: " << die << " + STR: "
                      << strength << " = " << total << " (Target 12)\n";

            if (die == 20 || (die != 1 && total >= 12)) {
                int damage = rollD6() + player.weaponsToolsEffort;
                if (die == 20 || player.offeredBlood) {
                    damage += rollD12();
                    std::cout << "Ultimate Effort!\n";
                }
                sarvas.hp -= damage;
                std::cout << "You deal " << damage << " damage to Sarvas.\n";
            } else {
                std::cout << "Your attack misses.\n";
            }
        }

        // Sarvas attacks once per round. His damage is capped for a solo hero.
        if (sarvas.hp > 0 && player.hp > 0) {
            enemyAttack(player, sarvas);
        }
        ++round;
    }

    return player.hp > 0 && sarvas.hp <= 0;
}

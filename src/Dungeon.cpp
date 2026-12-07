#include "Scenes.hpp"

#include "AsciiArt.hpp"
#include "Combat.hpp"
#include "Dice.hpp"
#include "GameUtils.hpp"
#include "Input.hpp"
#include "Inventory.hpp"
#include "Loot.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// Target for each way through the maze. Kept low so one hero has a fair shot.
const int kMazeTarget = 9;

// Loot the Shamblers. Returns false if the hero leaves the ruins.
bool lootShamblers(Player& player, int shamblers) {
    for (int i = 0; i < shamblers; ++i) {
        rollShamblerLoot(player);
    }
    printInventory(player);

    const std::vector<std::string> choices = {"Explore", "Quit"};
    if (readGameChoice("Choose: ", choices, player) == 2) {
        std::cout << "\nYou leave the ruins and return to the safety of Hal.\n";
        return false;
    }
    return true;
}

// Find the hidden entrance. Returns false if the hero turns back.
bool findSecretPassage(Player& player) {
    clearScreen();
    std::cout << "You search the broken stones and uncover a hidden entrance beneath the ruins.\n";

    const std::vector<std::string> choices = {"Enter the secret passage", "Quit"};
    if (readGameChoice("Choose: ", choices, player) == 2) {
        std::cout << "\nYou turn away from the entrance and leave the ruins.\n";
        return false;
    }
    return true;
}

bool ruinsScene(Player& player) {
    clearScreen();
    showRuins();
    std::cout << "\nYou reach the old ruins west of Hal. A strange mist rolls over the stones.\n"
              << "Shapes move in the fog.\n";
    showShambler();

    const int shamblers = rollD4();
    std::cout << "\nD4 roll: " << shamblers << " Shamblers emerge from the mist!\n";

    if (!fightEnemies(player, shamblers)) {
        return false;
    }

    const std::vector<std::string> choices = {"Loot", "Explore", "Quit"};
    const int choice = readGameChoice("Choose: ", choices, player);

    if (choice == 3) {
        std::cout << "\nYou leave the ruins and return to Hal.\n";
        return false;
    }

    if (choice == 1) {
        if (!lootShamblers(player, shamblers)) {
            return false;
        }
    } else {
        std::cout << "\nYou leave the Shambler remains behind.\n";
    }

    return findSecretPassage(player);
}

// The three ways to open the sealed door.
enum class DoorMethod { Blood, Strength, Intelligence };

// Dodge the arrow trap, then get the door open.
bool hallOfSacrificeScene(Player& player) {
    clearScreen();
    showHallOfSacrifice();
    std::cout << "\nBeyond an endless spiral stair, you enter a long hall. Manacled corpses "
              << "hang from the walls. Four massive snake-head statues line the passage.\n"
              << "Both ends slam shut behind you.\n"
              << "A floor plate triggers arrows hidden in the snake heads!\n";

    if (statCheck(player, Stat::Dexterity, 12, "Roll DEX to avoid the arrow trap.")) {
        std::cout << "You leap clear as arrows burst from the snake statues.\n";
    } else {
        const int damage = rollD4();
        player.hp = std::max(0, player.hp - damage);
        std::cout << "Arrows strike you for " << damage << " damage.\n"
                  << "HP: " << player.hp << "/" << player.maxHp << "\n";
        if (player.hp == 0) {
            return false;
        }
    }

    std::cout << "\nA sealed stone door blocks the far end of the hall.\n";

    bool triedStrength = false;
    bool triedIntelligence = false;

    while (true) {
        std::vector<std::string> choices;
        std::vector<DoorMethod> methods;

        // Blood needs more than 3 HP. It always opens the door, so the scene ends there.
        if (player.hp > 3) {
            choices.push_back("Offer 3 HP of your blood");
            methods.push_back(DoorMethod::Blood);
        }
        if (!triedStrength) {
            choices.push_back("Force the door open with STR");
            methods.push_back(DoorMethod::Strength);
        }
        if (!triedIntelligence) {
            choices.push_back("Study the sealed door for a hidden mechanism (INT)");
            methods.push_back(DoorMethod::Intelligence);
        }
        if (choices.empty()) {
            std::cout << "You cannot find another way through the sealed door.\n";
            return false;
        }

        const int selection = readGameChoice("Choose: ", choices, player);
        const DoorMethod method = methods[selection - 1];

        if (method == DoorMethod::Blood) {
            player.hp -= 3;
            player.offeredBlood = true;
            std::cout << "\nYou place 3 HP of your blood into the stained bowl. "
                      << "The stone door grinds open. The Serpent Gods have marked you.\n"
                      << "Your blood offering grants Ultimate Effort against Sarvas.\n";
            break;
        }

        if (method == DoorMethod::Strength) {
            triedStrength = true;
            if (statCheck(player, Stat::Strength, 13, "Roll STR to force the door open.")) {
                std::cout << "You strain against the stone and force it open.\n";
                break;
            }
        } else {
            triedIntelligence = true;
            if (statCheck(player, Stat::Intelligence, 13,
                          "You study the carved snake jaws and the worn ring on the door.")) {
                std::cout << "A loose stone set into a snake's jaw clicks under your fingers, "
                          << "and the sealed door grinds open.\n";
                break;
            }
        }
    }

    std::cout << "\nYou pass through the Hall of Sacrifice and descend deeper.\n";
    return true;
}

// Get through the Lapis Maze by sneaking (DEX) or luring the hoard away (INT).
// If the first try fails, the other route is still open before a fight.
bool lapisMazeScene(Player& player) {
    clearScreen();
    showLapisMaze();
    std::cout << "\nGreenish pillars rise from standing water. A huge hoard of mummified dead "
              << "wanders through the maze. Grave Slimes shift between the pillars.\n"
              << "At the far end, stone doors lead to the Entombed chamber.\n";

    const int shamblers = rollD4();
    const int slimes = rollD4();
    std::cout << "D4 roll: " << shamblers << " Shamblers.\n"
              << "D4 roll: " << slimes << " Grave Slimes.\n";

    const std::vector<std::string> firstChoices = {
        "Sneak past using DEX",
        "Lure the hoard away with a trick (INT)",
        "Fight the creatures"
    };
    const int firstChoice = readGameChoice("What do you do? ", firstChoices, player);

    if (firstChoice == 3) {
        std::cout << "\nYou ready your sword and face the hoard.\n";
        return fightEnemies(player, shamblers, slimes);
    }

    const bool firstIsSneak = (firstChoice == 1);
    const Stat firstStat = firstIsSneak ? Stat::Dexterity : Stat::Intelligence;
    const std::string firstDescription = firstIsSneak
        ? "Roll DEX to sneak between the pillars."
        : "Roll INT to lure the hoard away with a cunning trick.";

    if (statCheck(player, firstStat, kMazeTarget, firstDescription)) {
        std::cout << "You slip through the maze without being noticed.\n";
        return true;
    }

    // Offer the other route before the fight starts.
    const std::vector<std::string> secondChoices = {
        firstIsSneak ? "Try luring the hoard away with INT" : "Try sneaking with DEX",
        "Fight the creatures"
    };
    std::cout << "\nThe creatures begin to stir, but you still have time to try another way.\n";
    const int secondChoice = readGameChoice("What do you do? ", secondChoices, player);

    if (secondChoice == 1) {
        const Stat secondStat = firstIsSneak ? Stat::Intelligence : Stat::Dexterity;
        const std::string secondDescription = firstIsSneak
            ? "Roll INT to lure the hoard away with a trick."
            : "Roll DEX to sneak past the hoard.";

        if (statCheck(player, secondStat, kMazeTarget, secondDescription)) {
            std::cout << "The second attempt works. You reach the far doors safely.\n";
            return true;
        }
        std::cout << "The second attempt fails. The dead notice you!\n";
    } else {
        std::cout << "You choose to face the creatures directly.\n";
    }

    return fightEnemies(player, shamblers, slimes);
}

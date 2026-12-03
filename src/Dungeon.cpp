#include "Scenes.hpp"

#include "AsciiArt.hpp"
#include "Combat.hpp"
#include "Dice.hpp"
#include "GameUtils.hpp"
#include "Input.hpp"
#include "Inventory.hpp"
#include "Loot.hpp"

#include <iostream>
#include <string>
#include <vector>

// Defeat the Shamblers, then choose whether to loot, explore, or leave.
bool ruinsScene(Player& player) {
    clearScreen();
    art::ruins();
    std::cout << "\nYou reach the old ruins west of Hal. A strange mist rolls over the stones.\n"
              << "Shapes move in the fog.\n";

    const int shamblers = rollD4();
    std::cout << "\nD4 roll: " << shamblers
              << " Shamblers emerge from the mist!\n";

    if (!fightEnemies(player, shamblers)) {
        return false;
    }

    const std::vector<std::string> firstChoices = {
        "Loot",
        "Explore",
        "Quit"
    };
    const int choice = readGameChoice("Choose: ", firstChoices, player);

    if (choice == 3) {
        std::cout << "\nYou leave the ruins and return to Hal.\n";
        return false;
    }

    // Looting is optional. Choosing Explore immediately permanently skips it.
    if (choice == 1) {
        for (int i = 0; i < shamblers; ++i) {
            rollShamblerLoot(player);
        }
        printInventory(player);

        const std::vector<std::string> afterLoot = {"Explore", "Quit"};
        if (readGameChoice("Choose: ", afterLoot, player) == 2) {
            std::cout << "\nYou leave the ruins and return to the safety of Hal.\n";
            return false;
        }
    } else {
        std::cout << "\nYou leave the Shambler remains behind.\n";
    }

    clearScreen();
    std::cout << "You search the broken stones and uncover a hidden entrance beneath the ruins.\n";
    const std::vector<std::string> entranceChoices = {
        "Enter the secret passage",
        "Quit"
    };

    if (readGameChoice("Choose: ", entranceChoices, player) == 2) {
        std::cout << "\nYou turn away from the entrance and leave the ruins.\n";
        return false;
    }

    return true;
}

// Resolve the arrow trap, then let the hero open the sealed door.
bool hallOfSacrificeScene(Player& player) {
    clearScreen();
    art::hallOfSacrifice();
    std::cout << "\nBeyond an endless spiral stair, you enter a long hall. Manacled corpses "
              << "hang from the walls. Four massive snake-head statues line the passage.\n"
              << "Both ends slam shut behind you.\n"
              << "A floor plate triggers arrows hidden in the snake heads!\n";

    if (!statCheck(player, Stat::Dexterity, 12, "Roll DEX to avoid the arrow trap.")) {
        const int damage = rollD4();
        player.hp -= damage;
        if (player.hp < 0) player.hp = 0;
        std::cout << "Arrows strike you for " << damage << " damage.\n"
                  << "HP: " << player.hp << "/" << player.maxHp << "\n";
        if (player.hp == 0) return false;
    } else {
        std::cout << "You leap clear as arrows burst from the snake statues.\n";
    }

    std::cout << "\nA sealed stone door blocks the far end of the hall.\n";

    // A failed method disappears from the list, but another method can be tried.
    // The action codes keep the menu choice separate from the action's meaning.
    bool triedStrength = false;
    bool triedIntelligence = false;
    bool triedBlood = false;

    while (true) {
        std::vector<std::string> choices;
        std::vector<int> actionCodes;

        if (!triedBlood && player.hp > 3) {
            choices.push_back("Offer 3 HP of your blood");
            actionCodes.push_back(1);
        }
        if (!triedStrength) {
            choices.push_back("Force the door open with STR");
            actionCodes.push_back(2);
        }
        if (!triedIntelligence) {
            choices.push_back("Study the sealed door for a hidden mechanism (INT)");
            actionCodes.push_back(3);
        }
        if (choices.empty()) {
            std::cout << "You cannot find another way through the sealed door.\n";
            return false;
        }

        const int selection = readGameChoice("Choose: ", choices, player);
        const int action = actionCodes[selection - 1];

        if (action == 1) {
            player.hp -= 3;
            player.offeredBlood = true;
            triedBlood = true;
            std::cout << "\nYou place 3 HP of your blood into the stained bowl. "
                      << "The stone door grinds open. The Serpent Gods have marked you.\n"
                      << "Your blood offering grants Ultimate Effort against Sarvas.\n";
            break;
        }

        if (action == 2) {
            triedStrength = true;
            if (statCheck(player, Stat::Strength, 13,
                          "Roll STR to force the door open.")) {
                std::cout << "You strain against the stone and force it open.\n";
                break;
            }
        } else if (action == 3) {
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

// Let the hero avoid the Lapis Maze through either stealth or a distraction.
// If the first attempt fails, a second, different approach is still available.
bool lapisMazeScene(Player& player) {
    clearScreen();
    art::lapisMaze();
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

    const Stat firstStat = (firstChoice == 1) ? Stat::Dexterity : Stat::Intelligence;
    const int firstTarget = 9; // An EASY-style target gives a solo hero a fair chance.
    const std::string firstDescription = (firstChoice == 1)
        ? "Roll DEX to sneak between the pillars."
        : "Roll INT to lure the hoard away with a cunning trick.";

    if (statCheck(player, firstStat, firstTarget, firstDescription)) {
        std::cout << "You slip through the maze without being noticed.\n";
        return true;
    }

    // The player can try the other non-combat route before being forced to fight.
    const bool firstWasDexterity = (firstChoice == 1);
    const std::vector<std::string> secondChoices = {
        firstWasDexterity ? "Try luring the hoard away with INT" : "Try sneaking with DEX",
        "Fight the creatures"
    };
    std::cout << "\nThe creatures begin to stir, but you still have time to try another way.\n";
    const int secondChoice = readGameChoice("What do you do? ", secondChoices, player);

    if (secondChoice == 1) {
        const Stat secondStat = firstWasDexterity ? Stat::Intelligence : Stat::Dexterity;
        const std::string secondDescription = firstWasDexterity
            ? "Roll INT to lure the hoard away with a trick."
            : "Roll DEX to sneak past the hoard.";
        if (statCheck(player, secondStat, firstTarget, secondDescription)) {
            std::cout << "The second attempt works. You reach the far doors safely.\n";
            return true;
        }
        std::cout << "The second attempt fails. The dead notice you!\n";
    } else {
        std::cout << "You choose to face the creatures directly.\n";
    }

    return fightEnemies(player, shamblers, slimes);
}

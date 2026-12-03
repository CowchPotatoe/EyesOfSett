#include "GameUtils.hpp"

#include "CharacterTypes.hpp"
#include "Dice.hpp"
#include "Input.hpp"
#include "Inventory.hpp"

#include <iostream>

// Roll a D20 check using the selected stat and report the result.
bool statCheck(const Player& player, Stat stat, int target,
               const std::string& description) {
    const int die = rollD20();
    // The hero's Type can add a bonus to checks that use its key stat.
    const int modifier = getStat(player, stat) + abilityCheckBonus(player, stat);
    const int total = die + modifier;

    std::cout << "\n" << description << "\n"
              << "D20: " << die << " + Stat: " << modifier
              << " = " << total << " (Target " << target << ")\n";

    // A natural 20 is an automatic success; a natural 1 is an automatic failure.
    if (die == 20 || (die != 1 && total >= target)) {
        std::cout << (die == 20 ? "Critical success!\n" : "Success!\n");
        return true;
    }

    std::cout << "You fail the check.\n";
    return false;
}

// Show the game menu and keep Stats and Inventory separate from story choices.
int readGameChoice(const std::string& prompt,
                   const std::vector<std::string>& options,
                   Player& player,
                   bool inventoryUseConsumesTurn) {
    const int statsChoice = static_cast<int>(options.size()) + 1;
    const int inventoryChoice = static_cast<int>(options.size()) + 2;

    while (true) {
        // Show story/combat choices first, followed by separate status options.
        std::cout << "\n";
        for (int i = 0; i < static_cast<int>(options.size()); ++i) {
            std::cout << i + 1 << ". " << options[i] << "\n";
        }
        std::cout << statsChoice << ". Stats\n"
                  << inventoryChoice << ". Inventory\n";

        const int choice = readInt(prompt, 1, inventoryChoice);

        // Return only when the player selects an actual story/combat action.
        if (choice <= static_cast<int>(options.size())) {
            return choice;
        }

        if (choice == statsChoice) {
            // Stats stays on screen until Enter is pressed, then returns to the menu.
            printPlayerStatus(player);
            // Enter alone returns to the menu; there is nothing else to pick here.
            pauseForEnter("Press Enter to return to the menu...");
        } else {
            // Inventory may also allow the player to use a healing bandage.
            const bool usedBandage = manageInventory(player, inventoryUseConsumesTurn);

            // In combat, bandage use takes the player's action for this round.
            if (usedBandage && inventoryUseConsumesTurn) {
                std::cout << "\nUsing a bandage uses your turn.\n";
                return -1;
            }
        }

        std::cout << "\nReturning to the menu...\n";
    }
}

// Print a clear summary when the adventure ends.
void showEndScreen(const Player& player, bool victory, const std::string& message) {
    std::cout << "\n\n==================================================\n";
    if (victory) {
        std::cout << "                 SARVAS DEFEATED\n";
    } else {
        std::cout << "                  ADVENTURE OVER\n";
    }
    std::cout << "==================================================\n\n";
    std::cout << message << "\n\n";
    std::cout << "Hero: " << player.name << "\n";
    std::cout << "Final HP: " << player.hp << "/" << player.maxHp << "\n";
    std::cout << "Thank you for playing Eyes of Sett.\n";
}

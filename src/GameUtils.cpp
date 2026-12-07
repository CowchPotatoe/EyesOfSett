#include "GameUtils.hpp"

#include "CharacterTypes.hpp"
#include "Dice.hpp"
#include "Input.hpp"
#include "Inventory.hpp"

#include <iostream>

bool statCheck(const Player& player, Stat stat, int target, const std::string& description) {
    const int die = rollD20();
    // The Type can add a bonus to checks using its main stat.
    const int modifier = getStat(player, stat) + abilityCheckBonus(player, stat);
    const int total = die + modifier;

    std::cout << "\n" << description << "\n"
              << "D20: " << die << " + Stat: " << modifier
              << " = " << total << " (Target " << target << ")\n";

    // A natural 20 always succeeds and a natural 1 always fails.
    if (die == 20 || (die != 1 && total >= target)) {
        std::cout << (die == 20 ? "Critical success!\n" : "Success!\n");
        return true;
    }

    std::cout << "You fail the check.\n";
    return false;
}

int readGameChoice(const std::string& prompt,
                   const std::vector<std::string>& options,
                   Player& player,
                   bool inventoryUseConsumesTurn) {
    const int optionCount = static_cast<int>(options.size());
    const int statsChoice = optionCount + 1;
    const int inventoryChoice = optionCount + 2;

    while (true) {
        std::cout << "\n";
        for (int i = 0; i < optionCount; ++i) {
            std::cout << i + 1 << ". " << options[i] << "\n";
        }
        std::cout << statsChoice << ". Stats\n"
                  << inventoryChoice << ". Inventory\n";

        const int choice = readInt(prompt, 1, inventoryChoice);

        if (choice <= optionCount) {
            return choice;
        }

        if (choice == statsChoice) {
            printPlayerStatus(player);
            pauseForEnter("Press Enter to return to the menu...");
        } else {
            const bool usedBandage = manageInventory(player, inventoryUseConsumesTurn);

            // A bandage used in combat ends the turn.
            if (usedBandage && inventoryUseConsumesTurn) {
                std::cout << "\nUsing a bandage uses your turn.\n";
                return -1;
            }
        }

        std::cout << "\nReturning to the menu...\n";
    }
}

void showEndScreen(const Player& player, bool victory, const std::string& message) {
    const std::string rule(50, '=');

    std::cout << "\n\n" << rule << "\n"
              << (victory ? "                 SARVAS DEFEATED\n"
                          : "                  ADVENTURE OVER\n")
              << rule << "\n\n"
              << message << "\n\n"
              << "Hero: " << player.name << "\n"
              << "Final HP: " << player.hp << "/" << player.maxHp << "\n"
              << "Thank you for playing Eyes of Sett.\n";
}

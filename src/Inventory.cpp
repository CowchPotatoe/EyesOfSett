#include "Inventory.hpp"

#include "CharacterTypes.hpp"
#include "Dice.hpp"
#include "Input.hpp"

#include <algorithm>
#include <iostream>

bool addItem(Player& player, const Item& item) {
    // Bandages stack, so a second one just raises the count.
    for (Item& current : player.inventory.items) {
        if (current.name == item.name && current.type == ItemType::Consumable) {
            current.quantity += item.quantity;
            std::cout << "\nAdded " << item.name << " x" << item.quantity << ".\n";
            return true;
        }
    }

    if (static_cast<int>(player.inventory.items.size()) >= player.inventory.maxItems) {
        std::cout << "\nYour inventory is full. You cannot carry " << item.name << ".\n";
        return false;
    }

    player.inventory.items.push_back(item);
    std::cout << "\nYou received: " << item.name << "\n";
    return true;
}

bool hasItem(const Player& player, const std::string& itemName) {
    for (const Item& item : player.inventory.items) {
        if (item.name == itemName && item.quantity > 0) {
            return true;
        }
    }
    return false;
}

bool removeItem(Player& player, const std::string& itemName) {
    auto& items = player.inventory.items;
    for (auto it = items.begin(); it != items.end(); ++it) {
        if (it->name != itemName) {
            continue;
        }
        if (it->quantity > 1) {
            --it->quantity;
        } else {
            items.erase(it);
        }
        return true;
    }
    return false;
}

void printInventory(const Player& player) {
    std::cout << "\n========== INVENTORY ==========";
    if (player.inventory.items.empty()) {
        std::cout << "\nNo items.\n";
    } else {
        for (const Item& item : player.inventory.items) {
            std::cout << "\n- " << item.name;
            if (item.quantity > 1) {
                std::cout << " x" << item.quantity;
            }
            if (item.type == ItemType::Consumable) {
                std::cout << " (heals 1D4 HP)";
            }
            if (item.statBonus != Stat::None) {
                std::cout << " (+" << item.statBonusAmount << " "
                          << statShortName(item.statBonus) << ")";
            }
        }
        std::cout << "\n";
    }

    std::cout << "Slots: " << player.inventory.items.size()
              << "/" << player.inventory.maxItems << "\n"
              << "===============================\n";
}

bool useBandage(Player& player) {
    if (!hasItem(player, kHealingBandage)) {
        std::cout << "\nYou do not have a healing bandage.\n";
        return false;
    }
    if (player.hp >= player.maxHp) {
        std::cout << "\nYou are already at full HP. Save the bandage.\n";
        return false;
    }

    removeItem(player, kHealingBandage);

    // Some Types heal more. The Priest adds 1.
    const int healed = rollD4() + typeInfo(player.type).healBonus;
    const int oldHp = player.hp;
    player.hp = std::min(player.maxHp, player.hp + healed);

    std::cout << "\nYou use a healing bandage and recover "
              << player.hp - oldHp << " HP.\n";
    std::cout << "HP: " << player.hp << "/" << player.maxHp << "\n";
    return true;
}

bool manageInventory(Player& player, bool spendTurnWhenUsed) {
    bool usedBandage = false;

    while (true) {
        printInventory(player);

        const bool ownsBandage = hasItem(player, kHealingBandage);
        const bool canHeal = ownsBandage && player.hp < player.maxHp;

        // Nothing to use, so only going back is possible.
        if (!canHeal) {
            if (ownsBandage) {
                std::cout << "\nYou are already at full HP. Save your bandages.\n";
            }
            pauseForEnter("Press Enter to return to the menu...");
            return usedBandage;
        }

        std::cout << "\n1. Use a healing bandage\n"
                  << "Type 1 to use a bandage, or press Enter to return to the menu: ";
        std::string answer;
        std::getline(std::cin, answer);

        if (answer.empty()) {
            return usedBandage;
        }
        if (answer != "1") {
            std::cout << "Type 1 to use a bandage, or press Enter to go back.\n";
            continue;
        }

        if (useBandage(player)) {
            usedBandage = true;
            // In combat, healing uses the turn.
            if (spendTurnWhenUsed) {
                return true;
            }
        }
    }
}

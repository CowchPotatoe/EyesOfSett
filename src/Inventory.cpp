#include "Inventory.hpp"

#include "CharacterTypes.hpp"
#include "Dice.hpp"
#include "Input.hpp"

#include <algorithm>
#include <iostream>

namespace {

// Return the short stat label shown beside a simple stat-boosting drop.
const char* statLabel(Stat stat) {
    switch (stat) {
        case Stat::Strength: return "STR";
        case Stat::Dexterity: return "DEX";
        case Stat::Constitution: return "CON";
        case Stat::Intelligence: return "INT";
        case Stat::Wisdom: return "WIS";
        case Stat::Charisma: return "CHA";
        case Stat::None: return "";
    }
    return "";
}

} // namespace

// Add an item, stacking consumables when the hero already has one.
bool addItem(Player& player, const Item& item) {
    // Bandages share one inventory slot and increase their quantity.
    for (Item& current : player.inventory.items) {
        if (current.name == item.name && current.type == ItemType::Consumable) {
            current.quantity += item.quantity;
            std::cout << "\nAdded " << item.name << " x" << item.quantity << ".\n";
            return true;
        }
    }

    // Do not add a new item if all ten inventory slots are occupied.
    if (static_cast<int>(player.inventory.items.size()) >= player.inventory.maxItems) {
        std::cout << "\nYour inventory is full. You cannot carry " << item.name << ".\n";
        return false;
    }

    player.inventory.items.push_back(item);
    std::cout << "\nYou received: " << item.name << "\n";
    return true;
}

// Check whether the hero owns at least one item with this name.
bool hasItem(const Player& player, const std::string& itemName) {
    for (const Item& item : player.inventory.items) {
        if (item.name == itemName && item.quantity > 0) {
            return true;
        }
    }
    return false;
}

// Remove one copy of an item, deleting its inventory entry when quantity reaches zero.
bool removeItem(Player& player, const std::string& itemName) {
    for (auto it = player.inventory.items.begin(); it != player.inventory.items.end(); ++it) {
        if (it->name == itemName) {
            if (it->quantity > 1) {
                --it->quantity;
            } else {
                player.inventory.items.erase(it);
            }
            return true;
        }
    }
    return false;
}

// Display each item and its actual effect without mixing it into the Stats screen.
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
            if (item.healingAmount > 0) {
                std::cout << " (heals 1D4 HP)";
            }
            if (item.statBonus != Stat::None) {
                std::cout << " (+" << item.statBonusAmount << " "
                          << statLabel(item.statBonus) << ")";
            }
        }
        std::cout << "\n";
    }

    std::cout << "Slots: " << player.inventory.items.size()
              << "/" << player.inventory.maxItems << "\n"
              << "===============================\n";
}

// Use one bandage to restore a random 1D4 HP, without exceeding maximum HP.
bool useBandage(Player& player) {
    if (!hasItem(player, "Healing Bandage")) {
        std::cout << "\nYou do not have a healing bandage.\n";
        return false;
    }

    if (player.hp >= player.maxHp) {
        std::cout << "\nYou are already at full HP. Save the bandage.\n";
        return false;
    }

    removeItem(player, "Healing Bandage");
    // A Type can make bandages heal more (for example, the Priest's Healer).
    const int healed = rollD4() + typeInfo(player.type).healBonus;
    const int oldHp = player.hp;
    player.hp = std::min(player.maxHp, player.hp + healed);

    std::cout << "\nYou use a healing bandage and recover "
              << player.hp - oldHp << " HP.\n";
    std::cout << "HP: " << player.hp << "/" << player.maxHp << "\n";
    return true;
}

// Let the player use healing bandages from the Inventory screen.
// Pressing Enter on its own always returns to the previous menu.
// In combat, using one bandage immediately ends the player's turn.
bool manageInventory(Player& player, bool spendTurnWhenUsed) {
    bool usedBandage = false;

    while (true) {
        // Show the current items; the list refreshes after each change.
        printInventory(player);

        const bool ownsBandage = hasItem(player, "Healing Bandage");
        const bool canHeal = ownsBandage && player.hp < player.maxHp;

        // Nothing can be used right now, so the only option is to return.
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

        // Enter alone returns to the previous menu.
        if (answer.empty()) {
            return usedBandage;
        }

        if (answer != "1") {
            std::cout << "Type 1 to use a bandage, or press Enter to go back.\n";
            continue;
        }

        // A successful use consumes one bandage and restores 1D4 HP.
        if (useBandage(player)) {
            usedBandage = true;

            // Healing is an action in combat, so do not allow free extra turns.
            if (spendTurnWhenUsed) {
                return true;
            }
        }
    }
}

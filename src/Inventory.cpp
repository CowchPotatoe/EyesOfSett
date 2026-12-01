#include "Inventory.hpp"
#include "Input.hpp"

#include <iostream>

// Add an item to the carried inventory.
void addItem(Player& player, const Item& item) {

    // Make sure the player has room for another item.
    if (player.inventory.carried.size() >= player.inventory.maxCarried) {
        std::cout << "\nYour inventory is full!\n";
        return;
    }

    player.inventory.carried.push_back(item);

    std::cout << "\nYou received: " << item.name << "\n";
}

// Display everything the player is carrying and has equipped.
void printInventory(const Player& player) {

    std::cout << "\n========== INVENTORY ==========\n";

    // Display carried items.
    std::cout << "\nCARRIED ITEMS:\n";

    if (player.inventory.carried.empty()) {
        std::cout << "No items.\n";
    }
    else {
        for (int i = 0; i < player.inventory.carried.size(); i++) {
            const Item& item = player.inventory.carried[i];

            std::cout << i + 1 << ". " << item.name;

            if (item.quantity > 1) {
                std::cout << " x" << item.quantity;
            }

            std::cout << "\n";
        }
    }

    // Display equipped items.
    std::cout << "\nEQUIPPED ITEMS:\n";

    if (player.inventory.equipped.empty()) {
        std::cout << "Nothing equipped.\n";
    }
    else {
        for (int i = 0; i < player.inventory.equipped.size(); i++) {
            const Item& item = player.inventory.equipped[i];

            std::cout << i + 1 << ". " << item.name << "\n";
        }
    }

    std::cout << "\nCarried: "
              << player.inventory.carried.size() << "/"
              << player.inventory.maxCarried << "\n";

    std::cout << "Equipped: "
              << player.inventory.equipped.size() << "/"
              << player.inventory.maxEquipped << "\n";

    std::cout << "===============================\n";
}

// Move an item from carried inventory to equipped items.
void equipItem(Player& player) {

    if (player.inventory.carried.empty()) {
        std::cout << "\nYou have nothing to equip.\n";
        return;
    }

    if (player.inventory.equipped.size() >= player.inventory.maxEquipped) {
        std::cout << "\nYou cannot equip any more items.\n";
        return;
    }

    printInventory(player);

    const int choice = readInt(
        "\nWhich item would you like to equip? ",
        1,
        static_cast<int>(player.inventory.carried.size())
    );

    // Convert the player's selection into a vector index.
    int index = choice - 1;

    // Copy the selected item into the equipped list.
    player.inventory.equipped.push_back(
        player.inventory.carried[index]
    );

    // Remove the item from the carried list.
    player.inventory.carried.erase(
        player.inventory.carried.begin() + index
    );

    std::cout << "\nItem equipped!\n";

    // Update Defense after changing equipment.
    player.defense = calculateDefense(player);
}

// Move an item from equipped items back to carried inventory.
void unequipItem(Player& player) {

    if (player.inventory.equipped.empty()) {
        std::cout << "\nYou have nothing equipped.\n";
        return;
    }

    if (player.inventory.carried.size() >= player.inventory.maxCarried) {
        std::cout << "\nYour carried inventory is full.\n";
        return;
    }

    printInventory(player);

    const int choice = readInt(
        "\nWhich item would you like to unequip? ",
        1,
        static_cast<int>(player.inventory.equipped.size())
    );

    // Convert the player's selection into a vector index.
    int index = choice - 1;

    // Return the selected item to the carried inventory.
    player.inventory.carried.push_back(
        player.inventory.equipped[index]
    );

    // Remove it from the equipped list.
    player.inventory.equipped.erase(
        player.inventory.equipped.begin() + index
    );

    std::cout << "\nItem unequipped!\n";

    // Update Defense after changing equipment.
    player.defense = calculateDefense(player);
}

// Add together the stat bonuses from all equipped items.
StatBonuses getEquipmentBonuses(const Player& player) {

    StatBonuses bonuses;

    for (const Item& item : player.inventory.equipped) {
        bonuses.strength += item.bonuses.strength;
        bonuses.dexterity += item.bonuses.dexterity;
        bonuses.constitution += item.bonuses.constitution;
        bonuses.intelligence += item.bonuses.intelligence;
        bonuses.wisdom += item.bonuses.wisdom;
        bonuses.charisma += item.bonuses.charisma;
    }

    return bonuses;
}

// Calculate Defense from CON and equipped armor.
// Defense cannot exceed +10.
int calculateDefense(const Player& player) {
    // Get the player's Life Form and equipment bonuses.
    StatBonuses race = getLifeFormBonuses(player);
    StatBonuses equipment = getEquipmentBonuses(player);
    // Calculate the player's total Constitution.
    int totalConstitution = getTotalStat(
        player.constitution,
        race.constitution,
        equipment.constitution
    );
    int armorBonus = 0;
    // Add the Defense bonus from each equipped armor item.
    for (const Item& item : player.inventory.equipped) {

        if (item.type == ItemType::Armor) {
            armorBonus += item.defenseBonus;
        }
    }
    int defense = totalConstitution + armorBonus;
    // Defense cannot be higher than +10.
    if (defense > 10) {
        defense = 10;
    }

    return defense;
}

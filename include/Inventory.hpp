#ifndef INVENTORY_HPP
#define INVENTORY_HPP

#include "Player.hpp"

// Name of the healing item used in several places.
const char* const kHealingBandage = "Healing Bandage";

// Add an item. Consumables stack. Returns false if the inventory is full.
bool addItem(Player& player, const Item& item);

// True if the player has at least one of this item.
bool hasItem(const Player& player, const std::string& itemName);

// Remove one copy of an item.
bool removeItem(Player& player, const std::string& itemName);

// Print the inventory list.
void printInventory(const Player& player);

// Use one bandage. Returns false if there is none or HP is full.
bool useBandage(Player& player);

// Open the Inventory screen. Returns true if a bandage was used. If
// spendTurnWhenUsed is true, the first bandage use ends the screen right away.
bool manageInventory(Player& player, bool spendTurnWhenUsed = false);

#endif

#ifndef INVENTORY_HPP
#define INVENTORY_HPP

#include "Player.hpp"

// Basic inventory only. There is no separate carried/equipped system.
bool addItem(Player& player, const Item& item);
bool hasItem(const Player& player, const std::string& itemName);
bool removeItem(Player& player, const std::string& itemName);
void printInventory(const Player& player);

// Use one healing bandage. Returns false if the player has none or is at full HP.
bool useBandage(Player& player);

// Open the inventory screen. The player may use bandages before returning.
// When spendTurnWhenUsed is true, using a bandage ends the current combat turn.
// Returns true if at least one bandage was used.
bool manageInventory(Player& player, bool spendTurnWhenUsed = false);

#endif

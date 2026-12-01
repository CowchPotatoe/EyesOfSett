#ifndef INVENTORY_HPP
#define INVENTORY_HPP

#include "Player.hpp"

// Add an item to the player's carried inventory.
void addItem(Player& player, const Item& item);

// Display the player's carried and equipped items.
void printInventory(const Player& player);

// Equip an item from the carried inventory.
void equipItem(Player& player);

// Unequip an item and return it to the carried inventory.
void unequipItem(Player& player);

// Calculate all bonuses from currently equipped items.
StatBonuses getEquipmentBonuses(const Player& player);

// Calculate Defense using CON and equipped armor.
int calculateDefense(const Player& player);

#endif // INVENTORY_HPP

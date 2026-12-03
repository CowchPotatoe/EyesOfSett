#ifndef LOOT_HPP
#define LOOT_HPP

#include "Player.hpp"

// The hero starts with the weapon, a healing bandage, and the trinket of their Type.
void giveStartingGear(Player& player);

// Roll a simple drop for each defeated Shambler.
void rollShamblerLoot(Player& player);

#endif

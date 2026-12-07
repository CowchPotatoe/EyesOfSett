#ifndef LOOT_HPP
#define LOOT_HPP

#include "Player.hpp"

// Give the hero the starting weapon, one bandage, and the Type's trinket.
void giveStartingGear(Player& player);

// Roll one drop from a defeated Shambler.
void rollShamblerLoot(Player& player);

#endif

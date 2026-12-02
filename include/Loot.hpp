#ifndef LOOT_HPP
#define LOOT_HPP

#include "Player.hpp"

// The hero starts with one simple sword.
void giveStartingSword(Player& player);

// Roll a simple drop for each defeated Shambler.
void rollShamblerLoot(Player& player);

#endif

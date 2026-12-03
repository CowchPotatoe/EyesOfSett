#ifndef COMBAT_HPP
#define COMBAT_HPP

#include "Player.hpp"

// Fight the Shamblers and Grave Slimes in a room.
bool fightEnemies(Player& player, int shamblerCount, int slimeCount = 0);

// Fight Sarvas at the end of the adventure.
bool fightSarvas(Player& player);

#endif

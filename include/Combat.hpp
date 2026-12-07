#ifndef COMBAT_HPP
#define COMBAT_HPP

#include "Player.hpp"

// Fight Shamblers and Grave Slimes. Returns true if the hero wins.
bool fightEnemies(Player& player, int shamblerCount, int slimeCount = 0);

// Fight Sarvas. Returns true if the hero wins.
bool fightSarvas(Player& player);

#endif

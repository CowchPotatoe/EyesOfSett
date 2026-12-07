#ifndef GAME_UTILS_HPP
#define GAME_UTILS_HPP

#include "Player.hpp"

#include <string>
#include <vector>

// Roll D20 plus a stat against a target number.
bool statCheck(const Player& player, Stat stat, int target, const std::string& description);

// Show a numbered menu. Stats and Inventory are always listed last.
// Returns the picked option (1-based). If inventoryUseConsumesTurn is true and a
// bandage is used from Inventory, returns -1 so the caller can end the turn.
int readGameChoice(const std::string& prompt,
                   const std::vector<std::string>& options,
                   Player& player,
                   bool inventoryUseConsumesTurn = false);

// Show the ending screen.
void showEndScreen(const Player& player, bool victory, const std::string& message);

#endif

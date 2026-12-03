#ifndef GAME_UTILS_HPP
#define GAME_UTILS_HPP

#include "Player.hpp"

#include <string>
#include <vector>

// Roll D20 + the chosen stat against the current target.
bool statCheck(const Player& player, Stat stat, int target, const std::string& description);

// Display a numbered menu with separate Stats and Inventory options.
// Stats and Inventory have their own screens with Back behavior.
// Using a bandage from Inventory during combat returns -1 so the caller
// can end the player's turn.
int readGameChoice(const std::string& prompt,
                   const std::vector<std::string>& options,
                   Player& player,
                   bool inventoryUseConsumesTurn = false);

// Display the ending screen for a win, death, or decision to leave.
void showEndScreen(const Player& player, bool victory, const std::string& message);

#endif

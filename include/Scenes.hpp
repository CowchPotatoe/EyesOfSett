#ifndef SCENES_HPP
#define SCENES_HPP

#include "Player.hpp"

// Each scene returns false if the hero quits or is defeated.
bool townAndWellScene(Player& player);
bool ruinsScene(Player& player);
bool hallOfSacrificeScene(Player& player);
bool lapisMazeScene(Player& player);

#endif

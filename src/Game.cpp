#include "Game.hpp"
#include "AsciiArt.hpp"
#include "Combat.hpp"
#include "characterCreation.hpp"
#include "GameUtils.hpp"
#include "Loot.hpp"
#include "Input.hpp"
#include "Inventory.hpp"
#include "Player.hpp"
#include "Scenes.hpp"

#include <iostream>

// Run the adventure in story order, ending if the hero quits or is defeated.
// Each scene returns false when the player leaves or loses all HP.
void runGame() {
    art::title();
    std::cout << "The water in Hal has been poisoned. An ancient evil stirs below the sand.\n";

    Player player;
    createCharacter(player);
    giveStartingSword(player);
    printPlayerStatus(player);
    printInventory(player);

    std::cout << "\nYour journey begins in the desert village of Hal.\n";

    if (!townAndWellScene(player)) {
        showEndScreen(player, false, "You leave Hal without finding the source of the poisoned water.");
        return;
    }

    if (!ruinsScene(player)) {
        if (player.hp <= 0) {
            showEndScreen(player, false, "The darkness below the ruins claims another adventurer.");
        } else {
            showEndScreen(player, false, "You turn away from the ruins. The water in Hal remains poisoned.");
        }
        return;
    }

    if (!hallOfSacrificeScene(player)) {
        if (player.hp <= 0) {
            showEndScreen(player, false, "You fall in the Hall of Sacrifice.");
        } else {
            showEndScreen(player, false, "You cannot pass through the Hall of Sacrifice.");
        }
        return;
    }

    if (!lapisMazeScene(player)) {
        if (player.hp <= 0) {
            showEndScreen(player, false, "The creatures of the Lapis Maze overwhelm you.");
        } else {
            showEndScreen(player, false, "You retreat from the Lapis Maze.");
        }
        return;
    }

    clearScreen();
    art::entombed();
    std::cout << "\nAt the center of the underground pyramid, a figure stirs beside the Eyes of Sett.\n";
    art::sarvas();

    if (fightSarvas(player)) {
        clearScreen();
        showEndScreen(player, true,
            "Sarvas falls. The tomb grows quiet, the slime-cubes dissolve, and the poisoned spring can be cleansed. Hal has a chance to live.");
    } else {
        clearScreen();
        showEndScreen(player, false,
            "Sarvas's power is too much. The ancient serpent evil remains beneath the sand.");
    }
}

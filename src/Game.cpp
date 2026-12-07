#include "Game.hpp"

#include "AsciiArt.hpp"
#include "Combat.hpp"
#include "characterCreation.hpp"
#include "GameUtils.hpp"
#include "Input.hpp"
#include "Inventory.hpp"
#include "Loot.hpp"
#include "Player.hpp"
#include "Scenes.hpp"

#include <iostream>
#include <string>

// The hero left a scene early. Show the death text if they were defeated,
// otherwise show the text for leaving.
void endAfterScene(const Player& player, const std::string& defeatText,
                          const std::string& leaveText) {
    showEndScreen(player, false, player.hp <= 0 ? defeatText : leaveText);
}

void runGame() {
    showTitle();
    std::cout << "The water in Hal has been poisoned. An ancient evil stirs below the sand.\n";

    Player player;
    createCharacter(player);
    giveStartingGear(player);
    printPlayerStatus(player);
    printInventory(player);

    std::cout << "\nYour journey begins in the desert village of Hal.\n";

    if (!townAndWellScene(player)) {
        showEndScreen(player, false,
                      "You leave Hal without finding the source of the poisoned water.");
        return;
    }

    if (!ruinsScene(player)) {
        endAfterScene(player,
                      "The darkness below the ruins claims another adventurer.",
                      "You turn away from the ruins. The water in Hal remains poisoned.");
        return;
    }

    if (!hallOfSacrificeScene(player)) {
        endAfterScene(player,
                      "You fall in the Hall of Sacrifice.",
                      "You cannot pass through the Hall of Sacrifice.");
        return;
    }

    if (!lapisMazeScene(player)) {
        endAfterScene(player,
                      "The creatures of the Lapis Maze overwhelm you.",
                      "You retreat from the Lapis Maze.");
        return;
    }

    clearScreen();
    showEntombed();
    std::cout << "\nAt the center of the underground pyramid, a figure stirs beside the "
              << "Eyes of Sett.\n";
    pauseForEnter();

    // Sarvas gets his own screen first.
    clearScreen();
    showSarvas();
    std::cout << "\nThe chamber falls silent. One by one, the slime-cubes stop moving.\n"
              << "The Eyes of Sett flare with pale light, and a cold, patient voice\n"
              << "drifts through the stone: \"You have come a long way to die.\"\n"
              << "A tall shape steps out of the shadows, scales glinting, and draws its blade.\n";
    pauseForEnter();

    // Fight first, then clear the screen for the ending.
    const bool victory = fightSarvas(player);
    clearScreen();
    if (victory) {
        showEndScreen(player, true,
                      "Sarvas falls. The tomb grows quiet, the slime-cubes dissolve, "
                      "and the poisoned spring can be cleansed. Hal has a chance to live.");
    } else {
        showEndScreen(player, false,
                      "Sarvas's power is too much. The ancient serpent evil remains "
                      "beneath the sand.");
    }
}

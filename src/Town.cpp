#include "Scenes.hpp"

#include "AsciiArt.hpp"
#include "CharacterTypes.hpp"
#include "Dice.hpp"
#include "GameUtils.hpp"
#include "Input.hpp"

#include <iostream>
#include <string>
#include <vector>

// Lisette's Charisma check decides how much she tells the hero.
void talkToLisette(const Player& player) {
    clearScreen();
    showLisette();
    std::cout << "\nLisette, a worried villager with dust on her cloak, steps up beside you.\n"
              << "\"You are not from Hal, are you? Good. Tell me honestly: do you truly "
              << "intend to help us?\"\n";

    // Some Types add a bonus to Charisma checks.
    const int roll = rollD20();
    const int charisma = getStat(player, Stat::Charisma)
                       + abilityCheckBonus(player, Stat::Charisma);
    const int total = roll + charisma;

    std::cout << "\nCharisma check: D20 " << roll << " + CHA " << charisma
              << " = " << total << "\n";

    if (total >= 20) {
        std::cout << "Lisette holds your gaze and does not look away.\n"
                  << "\"Then you deserve the truth. The evil below is Sarvas, an ancient "
                  << "servant of the Snake Gods. He is waking beneath the ruins, and he is "
                  << "poisoning our water.\"\n";
    } else if (total >= 15) {
        std::cout << "Lisette glances around, then lowers her voice.\n"
                  << "\"The old ruins west of Hal are full of shambling dead. Beneath them, "
                  << "a stairway leads to a hall of snake statues and a strange maze. "
                  << "Something terrible waits beyond that.\"\n";
    } else if (total >= 10) {
        std::cout << "Lisette seems relieved that you are listening.\n"
                  << "\"The water is poisoned. The old ruins west of town may hold the "
                  << "cause. People have seen the dead walking there.\"\n";
    } else {
        std::cout << "Lisette is wary and answers with few words.\n"
                  << "\"I cannot say much. Whatever poisoned the water came from below. "
                  << "That is all I know.\"\n";
    }
}

void investigateWell() {
    clearScreen();
    showWell();
    std::cout << "\nYou lean over the central well. The stone rim is cracked and slick, "
              << "and an empty bucket hangs from a frayed rope.\n"
              << "The water is dark and smells of rot and iron. Black goo bubbles up "
              << "from the spring in slow, heavy pulses.\n"
              << "Odd, spore-like polyps cling to the stone just below the waterline. "
              << "They are pale and swollen, and they seem to shift when you look at them.\n"
              << "Whatever is poisoning Hal is rising from beneath the ruins to the west.\n";
}

bool townAndWellScene(Player& player) {
    clearScreen();
    showVillage();
    std::cout << "\nYou arrive in Hal. The villagers look sick, thirsty, and afraid.\n"
              << "Whispers spread about the central well and its poisoned water.\n"
              << "A woman named Lisette watches you from the edge of the square.\n"
              << typeInfo(player.type).townNote << "\n";

    bool investigatedWell = false;

    // Talking to Lisette is always the last choice, and it ends the scene.
    while (true) {
        std::vector<std::string> choices;
        if (!investigatedWell) {
            choices.push_back("Investigate the well");
        }
        choices.push_back("Talk to Lisette");

        const int picked = readGameChoice("What do you do? ", choices, player);
        if (picked == static_cast<int>(choices.size())) {
            break;
        }

        investigateWell();
        investigatedWell = true;
    }

    talkToLisette(player);

    std::cout << "\nLisette points west, toward a stretch of sand-covered ruins.\n"
              << "\"That is where you must go. Find the source and save our water.\"\n";
    pauseForEnter();

    return true;
}

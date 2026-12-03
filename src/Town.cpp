#include "Scenes.hpp"

#include "AsciiArt.hpp"
#include "Dice.hpp"
#include "GameUtils.hpp"
#include "Input.hpp"

#include <iostream>
#include <vector>

namespace {

// Lisette reveals more of the adventure when the hero earns her trust.
void talkToLisette(const Player& player) {
    art::liette();
    std::cout << "\nLisette, a worried villager, studies you carefully.\n"
              << "She asks whether you truly intend to help Hal.\n";

    const int roll = rollD20();
    const int charisma = getStat(player, Stat::Charisma);
    const int total = roll + charisma;

    std::cout << "\nCharisma check: D20 " << roll << " + CHA " << charisma
              << " = " << total << "\n";

    // Charisma determines how much of the danger Lisette is willing to share.
    if (total >= 20) {
        std::cout << "Lisette trusts you completely.\n"
                  << "\"The evil below is Sarvas, an ancient servant of the Snake Gods. "
                  << "He is waking beneath the ruins and poisoning our water.\"\n";
    } else if (total >= 15) {
        std::cout << "Lisette lowers her voice.\n"
                  << "\"The old ruins west of Hal are full of shambling dead. "
                  << "A stairway below them leads to a hall of snake statues and "
                  << "a strange maze. Something terrible waits beyond.\"\n";
    } else if (total >= 10) {
        std::cout << "Lisette seems relieved that you are listening.\n"
                  << "\"The water is poisoned. The old ruins west of town may hold "
                  << "the cause. People have seen the dead walking there.\"\n";
    } else {
        std::cout << "Lisette is cautious, but gives you one useful clue.\n"
                  << "\"Start at the village well. The water has turned foul. "
                  << "Whatever did this came from below.\"\n";
    }
}

// Show the black water and strange polyps inside Hal's well.
void investigateWell() {
    art::halWell();
    std::cout << "\nYou lean over the well and investigate its dark water.\n"
              << "Black goo bubbles up from the spring. Odd, spore-like polyps "
              << "cling to the stone below the waterline.\n"
              << "The spring is poisoned by something beneath the ruins.\n";
}

} // namespace

// Both ways of exploring Hal lead to the well and Lisette.
bool townAndWellScene(Player& player) {
    clearScreen();
    art::halVillage();
    std::cout << "\nYou arrive in Hal. The villagers look sick, thirsty, and afraid.\n"
              << "The central well bubbles strangely, and people whisper about "
              << "the poisoned water.\n";

    const std::vector<std::string> townChoices = {
        "Wander through the town",
        "Search for someone to talk to"
    };
    const int choice = readGameChoice("What do you do? ", townChoices, player);

    if (choice == 1) {
        std::cout << "\nYou wander through Hal's narrow stone streets and find the well.\n";
        investigateWell();
        std::cout << "\nA villager named Lisette approaches you.\n";
    } else {
        std::cout << "\nYou ask around for someone who knows what is happening.\n"
                  << "A villager named Lisette approaches and offers to help.\n";
        talkToLisette(player);
        std::cout << "\nLisette points you toward the central well.\n";
        investigateWell();
    }

    std::cout << "\nLisette waits beside the well.\n";
    const std::vector<std::string> lisetteChoices = {
        "Ask Lisette for more information",
        "Head toward the ruins"
    };
    const int next = readGameChoice("What do you do? ", lisetteChoices, player);

    if (next == 1) {
        talkToLisette(player);
    }

    std::cout << "\nLisette points west, toward a stretch of sand-covered ruins.\n"
              << "\"That is where you must go. Find the source and save our water.\"\n";
    return true;
}

#include "Scenes.hpp"

#include "AsciiArt.hpp"
#include "CharacterTypes.hpp"
#include "Dice.hpp"
#include "GameUtils.hpp"
#include "Input.hpp"

#include <iostream>
#include <string>
#include <vector>

// Town scene: the hero arrives in Hal, looks into the poisoned well, and then
// talks to Lisette. Talking to Lisette is the last step, and it leads to the ruins.
//
// The town is a hub menu. "Investigate the well" can be chosen once. After it
// is used, it disappears from the menu, and "Talk to Lisette" is the only choice.

namespace {

// Lisette makes a Charisma check. The result decides how much she reveals.
void talkToLisette(const Player& player) {
    clearScreen();
    art::liette();
    std::cout << "\nLisette, a worried villager with dust on her cloak, steps up beside you.\n"
              << "\"You are not from Hal, are you? Good. Tell me honestly: do you truly "
              << "intend to help us?\"\n";

    // Roll D20 + Charisma to see how much Lisette trusts the hero.
    const int roll = rollD20();
    // The hero's Type can add to Charisma checks (for example, the Bard's Thespian).
    const int charisma = getStat(player, Stat::Charisma) + abilityCheckBonus(player, Stat::Charisma);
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

// Show the central well and describe what the hero sees.
void investigateWell() {
    clearScreen();
    art::halWell();
    std::cout << "\nYou lean over the central well. The stone rim is cracked and slick, "
              << "and an empty bucket hangs from a frayed rope.\n"
              << "The water is dark and smells of rot and iron. Black goo bubbles up "
              << "from the spring in slow, heavy pulses.\n"
              << "Odd, spore-like polyps cling to the stone just below the waterline. "
              << "They are pale and swollen, and they seem to shift when you look at them.\n"
              << "Whatever is poisoning Hal is rising from beneath the ruins to the west.\n";
}

} // namespace

// The town and well scene. Returns true when the hero is ready to head for the ruins.
bool townAndWellScene(Player& player) {
    clearScreen();
    art::halVillage();
    std::cout << "\nYou arrive in Hal. The villagers look sick, thirsty, and afraid.\n"
              << "Whispers spread about the central well and its poisoned water.\n"
              << "A woman named Lisette watches you from the edge of the square.\n"
              << typeInfo(player.type).townNote << "\n";

    // Once the well has been investigated, this flag removes that option from the menu.
    bool investigatedWell = false;

    while (true) {
        // Build this turn's menu. Each entry is paired with an action code:
        // 1 = investigate the well, 2 = talk to Lisette.
        std::vector<std::string> choices;
        std::vector<int> actions;

        if (!investigatedWell) {
            choices.push_back("Investigate the well");
            actions.push_back(1);
        }
        choices.push_back("Talk to Lisette");
        actions.push_back(2);

        const int picked = readGameChoice("What do you do? ", choices, player);

        // Talking to Lisette ends the hub and moves the story toward the ruins.
        if (actions[picked - 1] == 2) {
            break;
        }

        // Investigating the well shows the description, then returns to the menu.
        investigateWell();
        investigatedWell = true;
    }

    talkToLisette(player);

    std::cout << "\nLisette points west, toward a stretch of sand-covered ruins.\n"
              << "\"That is where you must go. Find the source and save our water.\"\n";
    pauseForEnter();

    return true;
}

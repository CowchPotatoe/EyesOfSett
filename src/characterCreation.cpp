#include "characterCreation.hpp"

#include "CharacterTypes.hpp"
#include "Input.hpp"

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

// Character creation follows the Index Card RPG Player's Guide: name, Life Form,
// Type, a one-line story, then the Stat points and the Effort points.
//
// Points are handed out one category at a time. When they run out, the rest of
// the categories get 0. The last category always gets whatever is left.

// One stat or effort category in a point spread.
struct Slot {
    std::string label;   // Short name, e.g. "STR".
    std::string note;    // Short explanation from the Player's Guide.
    std::string bonus;   // Life Form bonus shown in the summary, if any.
    int* value;          // Where the chosen number is stored.
};

// Ask again until the player types something.
std::string readRequiredLine(const std::string& prompt) {
    std::string line;
    while (true) {
        std::cout << prompt;
        // Input has ended, so return whatever we have.
        if (!std::getline(std::cin, line)) {
            return line;
        }

        // Some terminals send arrow keys as control characters. Drop them.
        std::string cleaned;
        for (char c : line) {
            if (static_cast<unsigned char>(c) >= 32) {
                cleaned += c;
            }
        }
        if (!cleaned.empty()) {
            return cleaned;
        }
        std::cout << "Please enter at least one character.\n";
    }
}

// Ask for each category in turn, then show the totals and ask to keep them.
void spreadPoints(const std::string& title, std::vector<Slot>& slots, int total) {
    while (true) {
        std::cout << "\n" << title << " (" << total << " points to spread)\n";
        int left = total;

        for (std::size_t i = 0; i < slots.size(); ++i) {
            Slot& slot = slots[i];
            std::cout << "  " << slot.label << ": " << slot.note << "\n";

            if (i + 1 == slots.size()) {
                // The last category gets the leftover points.
                *slot.value = left;
                std::cout << "  " << slot.label << " receives the last " << left << " point(s).\n";
            } else if (left == 0) {
                *slot.value = 0;
                std::cout << "  No points left for " << slot.label << ".\n";
            } else {
                const std::string prompt = "  How many points for " + slot.label +
                                           "? (0-" + std::to_string(left) + "): ";
                *slot.value = readInt(prompt, 0, left);
                left -= *slot.value;
            }
        }

        std::cout << "\nYour choices:\n";
        for (const Slot& slot : slots) {
            std::cout << "  " << slot.label << ": " << *slot.value;
            if (!slot.bonus.empty()) {
                std::cout << "  (" << slot.bonus << ")";
            }
            std::cout << "\n";
        }

        if (readYesNo("Keep these values?")) {
            return;
        }
        std::cout << "Let's try that again.\n";
    }
}

// The weapon, ability, and trinket the chosen Type starts with.
void showTypeSummary(const Player& player) {
    const TypeInfo& info = typeInfo(player.type);
    std::cout << "\nStarting gear for a " << info.name << ":\n"
              << "  Weapon:  " << info.weaponName << " (attacks with "
              << statShortName(info.attackStat)
              << (info.usesMagic ? ", magic damage D10)\n" : ", damage D6)\n")
              << "  Ability: " << info.abilityName << " - " << info.abilityText << "\n"
              << "  Loot:    " << info.lootName << " (+1 " << statShortName(info.lootStat)
              << " while carried)\n"
              << "  Basic:   Healing Bandage\n";
}

void chooseLifeForm(Player& player) {
    std::cout << "\nChoose your Life Form:\n"
              << "1. Human   (+1 INT, +1 CHA)  Survivors of a fallen kingdom.\n"
              << "2. Dwarf   (+1 STR, +1 CON)  The durable 'stout folk' of the mountain halls.\n"
              << "3. Elf     (+1 DEX, +1 CHA)  Invaders of the North, and their dissidents.\n"
              << "4. Torton  (+1 CON, +1 Magic Effort)  "
              << "Star-faring refugees with an intuitive sense for magic.\n"
              << "5. Gerblin (+1 DEX, +1 Gun Effort)  "
              << "Former scapegoats, now a noble warrior people.\n";

    player.lifeForm = static_cast<LifeForm>(readInt("Selection: ", 1, 5));

    // Life Form Effort bonuses are set here, once.
    player.magicEffortBonus = (player.lifeForm == LifeForm::Torton) ? 1 : 0;
    player.gunEffortBonus = (player.lifeForm == LifeForm::Gerblin) ? 1 : 0;
}

void chooseCharacterType(Player& player) {
    std::cout << "\nChoose your Character Type:\n";
    for (int number = 1; number <= 6; ++number) {
        const TypeInfo& info = typeInfo(static_cast<CharacterType>(number));
        std::cout << number << ". " << info.name << " - " << info.tagline << "\n";
    }

    player.type = static_cast<CharacterType>(readInt("Selection: ", 1, 6));
    showTypeSummary(player);
}

void chooseStory(Player& player) {
    std::cout << "\nWrite a one-line story: what has changed in your life to start "
              << "this adventure?\n";
    player.story = readRequiredLine("> ");
}

void distributeStatPoints(Player& player) {
    const StatBonuses life = getLifeFormBonuses(player);
    auto lifeNote = [](int bonus) { return bonus ? std::string("Life Form +1") : std::string(); };

    // Rebuilt every time, so trying again starts from zero.
    std::vector<Slot> stats = {
        {"STR", "Melee fighting, bending bars, smashing doors.",
         lifeNote(life.strength), &player.strength},
        {"DEX", "Ranged attacks, nimble moves, stealth.",
         lifeNote(life.dexterity), &player.dexterity},
        {"CON", "Toughness, recovering HP, resisting poison.",
         lifeNote(life.constitution), &player.constitution},
        {"INT", "Spells, puzzles, recalling details, machines.",
         lifeNote(life.intelligence), &player.intelligence},
        {"WIS", "Intuition, a sixth sense, nature, healing.",
         lifeNote(life.wisdom), &player.wisdom},
        {"CHA", "Persuasion, resisting fear, battle cries.",
         lifeNote(life.charisma), &player.charisma},
    };

    spreadPoints("STAT POINTS: put them where your concept lives", stats, 6);
}

void distributeEffortPoints(Player& player) {
    std::cout << "\nEFFORT adds to your damage or success roll. "
              << "Put points where you want bigger results.\n";

    std::vector<Slot> effort = {
        {"Basic (D4)", "Bare hands, raw muscle, and deciphering.", "", &player.basicEffort},
        {"Weapons & Tools (D6)", "Swords, axes, and tools such as bandages.",
         "", &player.weaponsToolsEffort},
        {"Guns (D8)", "Firearms and ranged gear.",
         player.gunEffortBonus ? "Life Form +1" : "", &player.gunsEffort},
        {"Magic & Energy (D10)", "Spells, arcane energy, and healing magic.",
         player.magicEffortBonus ? "Life Form +1" : "", &player.magicEnergyEffort},
    };

    spreadPoints("EFFORT POINTS", effort, 4);
}

void createCharacter(Player& player) {
    std::cout << "\n========== CHARACTER CREATION ==========\n";

    std::cout << "\nEnter your character's name: ";
    player.name = readRequiredLine("");

    chooseLifeForm(player);
    chooseCharacterType(player);
    chooseStory(player);
    distributeStatPoints(player);
    distributeEffortPoints(player);

    std::cout << "\nCharacter created. Your adventure begins in Hal.\n";
}

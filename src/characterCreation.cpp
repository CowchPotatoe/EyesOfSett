#include "characterCreation.hpp"

#include "CharacterTypes.hpp"
#include "Input.hpp"

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

// Character creation follows the Index Card RPG Player's Guide, in order:
//   1. Name, Life Form, Type (which sets weapon, ability, and starting loot), and a one-line story
//   2. Six STAT points, spread in any array
//   3. Four EFFORT points for Basic, Weapons & Tools, Guns, and Magic & Energy
//
// Each point spread asks one question per category. Once the points run out,
// the remaining categories are set to 0 without asking again. The last category
// always receives whatever is left, so the totals are exact. A summary then asks
// the player to keep the numbers or try again.

namespace {

// One entry in a point-spreading step (a STAT or an EFFORT category).
struct Slot {
    std::string label;   // Short name shown to the player, e.g. "STR".
    std::string note;    // Short explanation from the Player's Guide.
    std::string bonus;   // Life Form bonus shown in the summary, if any.
    int* value;          // Where the chosen number is stored on the Player.
};

// Read a line of text and keep asking until it is not empty.
std::string readRequiredLine(const std::string& prompt) {
    std::string line;
    while (true) {
        std::cout << prompt;
        // If input ends, return what we have so the program cannot loop forever.
        if (!std::getline(std::cin, line)) return line;

        // Drop control characters, such as arrow-key codes some terminals send.
        std::string cleaned;
        for (char c : line) {
            if (static_cast<unsigned char>(c) >= 32) cleaned += c;
        }
        if (!cleaned.empty()) return cleaned;
        std::cout << "Please enter at least one character.\n";
    }
}

// Ask for a value for each slot in turn. The last slot receives the leftover
// points. If the points run out early, the remaining slots are set to 0.
// Repeats until the player confirms the summary.
void spreadPoints(const std::string& title, std::vector<Slot>& slots, int total) {
    while (true) {
        std::cout << "\n" << title << " (" << total << " points to spread)\n";
        int left = total;

        for (std::size_t i = 0; i < slots.size(); ++i) {
            Slot& slot = slots[i];
            std::cout << "  " << slot.label << ": " << slot.note << "\n";

            if (i + 1 == slots.size()) {
                // The final slot takes whatever is left, so the total is always exact.
                *slot.value = left;
                std::cout << "  " << slot.label << " receives the last " << left << " point(s).\n";
            } else if (left == 0) {
                // Nothing is left to give, so do not ask again.
                *slot.value = 0;
                std::cout << "  No points left for " << slot.label << ".\n";
            } else {
                const std::string prompt = "  How many points for " + slot.label +
                                           "? (0-" + std::to_string(left) + "): ";
                *slot.value = readInt(prompt, 0, left);
                left -= *slot.value;
            }
        }

        // Show the final numbers, including any Life Form bonus, before confirming.
        std::cout << "\nYour choices:\n";
        for (const Slot& slot : slots) {
            std::cout << "  " << slot.label << ": " << *slot.value;
            if (!slot.bonus.empty()) std::cout << "  (" << slot.bonus << ")";
            std::cout << "\n";
        }

        if (readYesNo("Keep these values?")) return;
        std::cout << "Let's try that again.\n";
    }
}

// Show the weapon, ability, and loot the chosen Type starts with.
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

} // namespace

// Choose a Life Form. Its stat or Effort bonus is applied automatically in getStat()
// and in the Effort bonus fields.
void chooseLifeForm(Player& player) {
    std::cout << "\nChoose your Life Form:\n"
              << "1. Human   (+1 INT, +1 CHA)  Survivors of a fallen kingdom.\n"
              << "2. Dwarf   (+1 STR, +1 CON)  The durable 'stout folk' of the mountain halls.\n"
              << "3. Elf     (+1 DEX, +1 CHA)  Invaders of the North, and their dissidents.\n"
              << "4. Torton  (+1 CON, +1 Magic Effort)  Star-faring refugees with an intuitive sense for magic.\n"
              << "5. Gerblin (+1 DEX, +1 Gun Effort)  Former scapegoats, now a noble warrior people.\n";

    player.lifeForm = static_cast<LifeForm>(readInt("Selection: ", 1, 5));

    // Life Forms that grant an Effort bonus add it here, once, at creation.
    player.magicEffortBonus = (player.lifeForm == LifeForm::Torton) ? 1 : 0;
    player.gunEffortBonus = (player.lifeForm == LifeForm::Gerblin) ? 1 : 0;
}

// Choose a Type. The Type's name and tagline come from CharacterTypes.cpp,
// and its starting gear is shown right after the choice.
void chooseCharacterType(Player& player) {
    std::cout << "\nChoose your Character Type:\n";
    for (int number = 1; number <= 6; ++number) {
        const TypeInfo& info = typeInfo(static_cast<CharacterType>(number));
        std::cout << number << ". " << info.name << " - " << info.tagline << "\n";
    }

    player.type = static_cast<CharacterType>(readInt("Selection: ", 1, 6));
    showTypeSummary(player);
}

// Ask for the one-line story the Player's Guide asks for: what is happening now.
void chooseStory(Player& player) {
    std::cout << "\nWrite a one-line story: what has changed in your life to start this adventure?\n";
    player.story = readRequiredLine("> ");
}

// Spread the six STAT points. Life Form bonuses are shown next to each STAT
// so the player can see the total they are building toward.
void distributeStatPoints(Player& player) {
    const StatBonuses life = getLifeFormBonuses(player);

    // Build the list fresh each time so a redo starts from zero.
    std::vector<Slot> stats = {
        {"STR", "Melee fighting, bending bars, smashing doors.", life.strength ? "Life Form +1" : "", &player.strength},
        {"DEX", "Ranged attacks, nimble moves, stealth.", life.dexterity ? "Life Form +1" : "", &player.dexterity},
        {"CON", "Toughness, recovering HP, resisting poison.", life.constitution ? "Life Form +1" : "", &player.constitution},
        {"INT", "Spells, puzzles, recalling details, machines.", life.intelligence ? "Life Form +1" : "", &player.intelligence},
        {"WIS", "Intuition, a sixth sense, nature, healing.", life.wisdom ? "Life Form +1" : "", &player.wisdom},
        {"CHA", "Persuasion, resisting fear, battle cries.", life.charisma ? "Life Form +1" : "", &player.charisma},
    };

    spreadPoints("STAT POINTS: put them where your concept lives", stats, 6);
}

// Spread the four EFFORT points. Effort is the extra die added to a successful
// attack or task, so each point makes that category's roll bigger.
void distributeEffortPoints(Player& player) {
    std::cout << "\nEFFORT adds to your damage or success roll. Put points where you want bigger results.\n";

    std::vector<Slot> effort = {
        {"Basic (D4)", "Bare hands, raw muscle, and deciphering.", "", &player.basicEffort},
        {"Weapons & Tools (D6)", "Swords, axes, and tools such as bandages.", "", &player.weaponsToolsEffort},
        {"Guns (D8)", "Firearms and ranged gear.", player.gunEffortBonus ? "Life Form +1" : "", &player.gunsEffort},
        {"Magic & Energy (D10)", "Spells, arcane energy, and healing magic.", player.magicEffortBonus ? "Life Form +1" : "", &player.magicEnergyEffort},
    };

    spreadPoints("EFFORT POINTS", effort, 4);
}

// Run character creation in the same order as the Player's Guide.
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

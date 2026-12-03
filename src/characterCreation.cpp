#include "characterCreation.hpp"

#include "Input.hpp"

#include <iostream>
#include <string>
#include <vector>

// Character creation follows the Index Card RPG Player's Guide, in order:
//   1. Name, Life Form, Type, and a one-line story
//   2. Six STAT points, spread in any array
//   3. Four EFFORT points for Basic, Weapons & Tools, Guns, and Magic & Energy
//
// Points are entered one at a time. The screen always shows how many points
// are left, and the final entry takes whatever remains, so the totals are exact.
// After each spread, a summary is shown and the player can keep it or redo it.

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
        if (!line.empty()) return line;
        std::cout << "Please enter at least one character.\n";
    }
}

// Ask for a value for each slot in turn. The last slot receives the leftover
// points automatically. Repeats until the player confirms the summary.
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

// Choose a Type. The Type describes the hero's role; it is shown on the sheet.
void chooseCharacterType(Player& player) {
    std::cout << "\nChoose your Character Type:\n"
              << "1. Warrior  - A master of steel who can take a beating.\n"
              << "2. Hunter   - A marksman with a knack for survival.\n"
              << "3. Shadow   - A master of stealth and subterfuge.\n"
              << "4. Bard     - An inspiring and devious tale-teller.\n"
              << "5. Mage     - A collector and conduit of arcane secrets.\n"
              << "6. Priest   - A righteous avatar of divine might.\n";

    player.type = static_cast<CharacterType>(readInt("Selection: ", 1, 6));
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

// Spend the four EFFORT points one at a time. Each choice adds one point to a
// category, and the screen always shows the points left and what each category
// holds. Option 0 clears all points so the player can start over.
void distributeEffortPoints(Player& player) {
    const int totalPoints = 4;

    std::vector<Slot> effort = {
        {"Basic (D4)", "Bare hands, raw muscle, and deciphering.", "", &player.basicEffort},
        {"Weapons & Tools (D6)", "Swords, axes, and tools such as bandages.", "", &player.weaponsToolsEffort},
        {"Guns (D8)", "Firearms and ranged gear.", player.gunEffortBonus ? "Life Form +1" : "", &player.gunsEffort},
        {"Magic & Energy (D10)", "Spells, arcane energy, and healing magic.", player.magicEffortBonus ? "Life Form +1" : "", &player.magicEnergyEffort},
    };

    while (true) {
        // Each new attempt starts with every category at zero.
        for (Slot& slot : effort) *slot.value = 0;
        int left = totalPoints;

        // Keep asking until every point has been placed.
        while (left > 0) {
            std::cout << "\nEFFORT POINTS: " << left << " left to spend\n";
            for (std::size_t i = 0; i < effort.size(); ++i) {
                const Slot& slot = effort[i];
                std::cout << "  " << (i + 1) << ". " << slot.label << ": " << *slot.value;
                if (!slot.bonus.empty()) std::cout << "  (" << slot.bonus << ")";
                std::cout << "\n     " << slot.note << "\n";
            }
            std::cout << "  0. Start over\n";

            const int pick = readInt("Add a point to which category? ", 0, static_cast<int>(effort.size()));
            if (pick == 0) {
                for (Slot& slot : effort) *slot.value = 0;
                left = totalPoints;
                continue;
            }

            *effort[pick - 1].value += 1;
            --left;
        }

        std::cout << "\nYour choices:\n";
        for (const Slot& slot : effort) {
            std::cout << "  " << slot.label << ": " << *slot.value << "\n";
        }

        if (readYesNo("Keep these values?")) return;
        std::cout << "Let's try that again.\n";
    }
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

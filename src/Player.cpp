#include "Player.hpp"
#include "Inventory.hpp"
#include "Input.hpp"

#include <iostream>
#include <sstream>
#include <string>

// Return the stat bonuses provided by the player's Life Form.
// These bonuses are calculated separately from the base stats.
StatBonuses getLifeFormBonuses(const Player& player) {

    StatBonuses bonuses;

    switch (player.lifeForm) {

        case LifeForm::Human:
            bonuses.intelligence = 1;
            bonuses.charisma = 1;
            break;

        case LifeForm::Dwarf:
            bonuses.strength = 1;
            bonuses.constitution = 1;
            break;

        case LifeForm::Elf:
            bonuses.dexterity = 1;
            bonuses.charisma = 1;
            break;

        case LifeForm::Torton:
            bonuses.constitution = 1;
            break;

        case LifeForm::Gerblin:
            bonuses.dexterity = 1;
            break;
    }

    return bonuses;
}

// Calculate a stat from its base value, Life Form bonus,
// and currently equipped item bonuses.
int getTotalStat(
    int startingStat,
    int lifeFormBonus,
    int equipmentBonus
) {
    return startingStat + lifeFormBonus + equipmentBonus;
}

// Let the player choose their Life Form.
void chooseLifeForm(Player& player) {

    std::cout << "\nChoose your Life Form:\n"
              << "1. Human   - +1 INT, +1 CHA\n"
              << "2. Dwarf   - +1 STR, +1 CON\n"
              << "3. Elf     - +1 DEX, +1 CHA\n"
              << "4. Torton  - +1 CON, +1 Magic Effort\n"
              << "5. Gerblin - +1 DEX, +1 Gun Effort\n";

    const int choice = readInt("Selection: ", 1, 5);

    // Convert the player's selection into a Life Form.
    player.lifeForm = static_cast<LifeForm>(choice);

    // Reset both Effort bonuses before applying the new Life Form.
    player.magicEffortBonus = 0;
    player.gunEffortBonus = 0;

    // Apply the special Effort bonus for the selected Life Form.
    if (player.lifeForm == LifeForm::Torton) {
        player.magicEffortBonus = 1;
    }
    else if (player.lifeForm == LifeForm::Gerblin) {
        player.gunEffortBonus = 1;
    }
}

// Let the player choose their Character Type.
void chooseCharacterType(Player& player) {

    std::cout << "\nChoose your Character Type:\n"
              << "1. Warrior - skilled with weapons and combat\n"
              << "2. Hunter  - skilled with bows, traps, and survival\n"
              << "3. Shadow  - skilled with stealth and deception\n"
              << "4. Bard    - skilled with persuasion and inspiration\n"
              << "5. Mage    - skilled with arcane magic\n"
              << "6. Priest  - skilled with healing and divine magic\n";

    const int choice = readInt("Selection: ", 1, 6);

    player.type = static_cast<CharacterType>(choice);
}

// Let the player enter their character's personal story.
void chooseStory(Player& player) {

    std::cout << "\nWhat is your character's story?\n";
    std::getline(std::cin, player.story);
}

// Let the player distribute all 6 starting STAT POINTS.
// Enter values in STR, DEX, CON, INT, WIS, CHA order.
void distributeStatPoints(Player& player) {

    std::string line;

    while (true) {

        std::cout << "\nDistribute your 6 starting STAT POINTS.\n"
                  << "Enter values in this order:\n"
                  << "STR DEX CON INT WIS CHA\n\n"
                  << "Example: 2 1 1 1 1 0\n";

        std::cout << "Your stats: ";
        std::getline(std::cin, line);

        std::istringstream input(line);

        int str, dex, con, intel, wis, cha;
        std::string extra;

        // Make sure exactly six whole-number values were entered.
        if (!(input >> str >> dex >> con >> intel >> wis >> cha)
            || (input >> extra)) {

            std::cout << "Please enter exactly six numbers.\n";
            continue;
        }

        // Make sure no stat is negative and all six points are used.
        if (str < 0 || dex < 0 || con < 0 ||
            intel < 0 || wis < 0 || cha < 0 ||
            str + dex + con + intel + wis + cha != 6) {

            std::cout << "You must distribute exactly 6 points.\n";
            continue;
        }

        // Add the player's chosen points to their base stats.
        player.strength += str;
        player.dexterity += dex;
        player.constitution += con;
        player.intelligence += intel;
        player.wisdom += wis;
        player.charisma += cha;

        break;
    }

    std::cout << "\nYour starting stats have been saved!\n";
}

// Let the player distribute all 4 starting EFFORT POINTS.
// Enter values in Basic, Weapons & Tools, Guns, Magic & Energy order.
void distributeEffortPoints(Player& player) {

    std::string line;

    while (true) {

        std::cout << "\nDistribute your 4 starting EFFORT POINTS.\n"
                  << "Enter values in this order:\n"
                  << "Basic Weapons/Tools Guns Magic/Energy\n\n"
                  << "Example: 1 1 1 1\n";

        std::cout << "Your Effort: ";
        std::getline(std::cin, line);

        std::istringstream input(line);

        int basic, weaponsTools, guns, magicEnergy;
        std::string extra;

        // Make sure exactly four whole-number values were entered.
        if (!(input >> basic >> weaponsTools >> guns >> magicEnergy)
            || (input >> extra)) {

            std::cout << "Please enter exactly four numbers.\n";
            continue;
        }

        // Make sure no Effort value is negative and all four points are used.
        if (basic < 0 || weaponsTools < 0 ||
            guns < 0 || magicEnergy < 0 ||
            basic + weaponsTools + guns + magicEnergy != 4) {

            std::cout << "You must distribute exactly 4 points.\n";
            continue;
        }

        // Save the player's Effort distribution.
        player.basicEffort = basic;
        player.weaponsToolsEffort = weaponsTools;
        player.gunsEffort = guns;
        player.magicEnergyEffort = magicEnergy;

        break;
    }

    std::cout << "\nYour Effort points have been saved!\n";
}

// Determine the primary stat used for an attack.
// Include Life Form and equipped equipment bonuses.
int attackAbility(const Player& player) {

    // Get bonuses from the selected Life Form.
    StatBonuses race = getLifeFormBonuses(player);

    // Get bonuses from currently equipped items.
    StatBonuses equipment = getEquipmentBonuses(player);

    switch (player.type) {

        case CharacterType::Warrior:
            return getTotalStat(
                player.strength,
                race.strength,
                equipment.strength
            );

        case CharacterType::Hunter:
        case CharacterType::Shadow:
            return getTotalStat(
                player.dexterity,
                race.dexterity,
                equipment.dexterity
            );

        case CharacterType::Bard:
            return getTotalStat(
                player.charisma,
                race.charisma,
                equipment.charisma
            );

        case CharacterType::Mage:
            return getTotalStat(
                player.intelligence,
                race.intelligence,
                equipment.intelligence
            );

        case CharacterType::Priest:
            return getTotalStat(
                player.wisdom,
                race.wisdom,
                equipment.wisdom
            );
    }

    // Return Strength as a fallback.
    return getTotalStat(
        player.strength,
        race.strength,
        equipment.strength
    );
}

// Display stats as TOTAL (WITHOUT EQUIPMENT).
// Example: CHA: 15 (10) means 10 before equipment and +5 from equipment.
void printPlayerStatus(const Player& player) {

    // Get all bonuses from the player's Life Form.
    StatBonuses race = getLifeFormBonuses(player);

    // Get all bonuses from currently equipped items.
    StatBonuses equipment = getEquipmentBonuses(player);

    std::cout << "\n========== CHARACTER STATUS ==========\n"
              << "Name: " << player.name << "\n"
              << "HP: " << player.hp << "/" << player.maxHp << "\n\n";

    // Display the six stats.
    std::cout << "STATS:\n";

    // Strength.
    std::cout << "STR: "
              << getTotalStat(player.strength, race.strength,
                              equipment.strength)
              << " (" << player.strength + race.strength << ")\n";

    // Dexterity.
    std::cout << "DEX: "
              << getTotalStat(player.dexterity, race.dexterity,
                              equipment.dexterity)
              << " (" << player.dexterity + race.dexterity << ")\n";

    // Constitution.
    std::cout << "CON: "
              << getTotalStat(player.constitution, race.constitution,
                              equipment.constitution)
              << " (" << player.constitution + race.constitution << ")\n";

    // Intelligence.
    std::cout << "INT: "
              << getTotalStat(player.intelligence, race.intelligence,
                              equipment.intelligence)
              << " (" << player.intelligence + race.intelligence << ")\n";

    // Wisdom.
    std::cout << "WIS: "
              << getTotalStat(player.wisdom, race.wisdom,
                              equipment.wisdom)
              << " (" << player.wisdom + race.wisdom << ")\n";

    // Charisma.
    std::cout << "CHA: "
              << getTotalStat(player.charisma, race.charisma,
                              equipment.charisma)
              << " (" << player.charisma + race.charisma << ")\n";

    // Display the player's Effort values, including Life Form bonuses.
    std::cout << "\nEFFORT:\n"
              << "Basic: "
              << player.basicEffort << "\n"
              << "Weapons & Tools: "
              << player.weaponsToolsEffort << "\n"
              << "Guns: "
              << player.gunsEffort + player.gunEffortBonus << "\n"
              << "Magic & Energy: "
              << player.magicEnergyEffort + player.magicEffortBonus << "\n";

    // Display Defense using the current CON and equipped armor.
    std::cout << "\nDefense: " << calculateDefense(player) << "\n";

    std::cout << "======================================\n";
}

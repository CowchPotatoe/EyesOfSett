#include "characterCreation.hpp"
#include "Input.hpp"

#include <iostream>
#include <sstream>
#include <string>

// Let the player enter their Hero / Adventurer Name.
void chooseName(Player& player) {

    std::cout << "\nEnter your Hero / Adventurer Name: ";
    std::getline(std::cin >> std::ws, player.name);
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

    // Convert the selection into a Life Form.
    player.lifeForm = static_cast<LifeForm>(choice);

    // Reset both Effort bonuses before applying the selected bonus.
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

    std::cout << "\nEnter your character's story:\n";
    std::getline(std::cin >> std::ws, player.story);
}

// Let the player choose one Starting Ability based on Character Type.
void chooseStartingAbility(Player& player) {

    std::string abilities[3];

    std::cout << "\nChoose your Starting Ability:\n";

    // Display the abilities available to the selected Character Type.
    switch (player.type) {

        case CharacterType::Warrior:
            abilities[0] = "Slayer";
            abilities[1] = "Defender";
            abilities[2] = "Pit Fighter";
            break;

        case CharacterType::Hunter:
            abilities[0] = "Quick Draw";
            abilities[1] = "Dead Eye";
            abilities[2] = "Trap Expert";
            break;

        case CharacterType::Shadow:
            abilities[0] = "Assassin";
            abilities[1] = "Thief";
            abilities[2] = "Scout";
            break;

        case CharacterType::Bard:
            abilities[0] = "Battle Hymn";
            abilities[1] = "Provoker";
            abilities[2] = "Thespian";
            break;

        case CharacterType::Mage:
            abilities[0] = "Spell Scholar";
            abilities[1] = "Wild Power";
            abilities[2] = "Dark Pact";
            break;

        case CharacterType::Priest:
            abilities[0] = "Elemental";
            abilities[1] = "Healer";
            abilities[2] = "Monk";
            break;
    }

    // Display the three available choices.
    for (int i = 0; i < 3; i++) {
        std::cout << i + 1 << ". " << abilities[i] << "\n";
    }

    const int choice = readInt("Selection: ", 1, 3);

    // Save the selected ability.
    player.startingAbility = abilities[choice - 1];

    std::cout << "\nStarting Ability selected: "
              << player.startingAbility << "\n";
}

// Let the player choose one Starting Loot item based on Character Type.
void chooseStartingLoot(Player& player) {

    std::string loot[3];

    std::cout << "\nChoose your Starting Loot:\n";

    // Display the loot available to the selected Character Type.
    switch (player.type) {

        case CharacterType::Warrior:
            loot[0] = "Weapon Gem";
            loot[1] = "Shield Glove";
            loot[2] = "Battle Standard";
            break;

        case CharacterType::Hunter:
            loot[0] = "Crystal Scope";
            loot[1] = "Arcane Cartridge";
            loot[2] = "Trap Launcher";
            break;

        case CharacterType::Shadow:
            loot[0] = "Dagger Kit";
            loot[1] = "Spider Claws";
            loot[2] = "Pocket Cloak";
            break;

        case CharacterType::Bard:
            loot[0] = "Fine Instrument";
            loot[1] = "Heirloom";
            loot[2] = "Reverse Cloak";
            break;

        case CharacterType::Mage:
            loot[0] = "Astral Grimoire";
            loot[1] = "Memory Ring";
            loot[2] = "Master's Skull";
            break;

        case CharacterType::Priest:
            loot[0] = "Greenstaff";
            loot[1] = "Book of Truths";
            loot[2] = "Amber Beads";
            break;
    }

    // Display the three available choices.
    for (int i = 0; i < 3; i++) {
        std::cout << i + 1 << ". " << loot[i] << "\n";
    }

    const int choice = readInt("Selection: ", 1, 3);

    // Save the selected loot item.
    player.startingLoot = loot[choice - 1];

    std::cout << "\nStarting Loot selected: "
              << player.startingLoot << "\n";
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

        // Save the player's chosen points to their base stats.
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

// Run all character creation steps in order.
void createCharacter(Player& player) {

    std::cout << "\n========== CHARACTER CREATION ==========\n";

    chooseName(player);
    chooseLifeForm(player);
    chooseCharacterType(player);
    chooseStory(player);

    chooseStartingAbility(player);
    chooseStartingLoot(player);

    distributeStatPoints(player);
    distributeEffortPoints(player);

    std::cout << "\nCharacter creation complete!\n";
}
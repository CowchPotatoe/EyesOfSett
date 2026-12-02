#include "characterCreation.hpp"
#include "Input.hpp"

#include <iostream>
#include <sstream>
#include <string>

// Ask for the hero name and preserve spaces in the response.
void chooseName(Player& player) {
    std::cout << "\nEnter your character's name: ";
    std::getline(std::cin >> std::ws, player.name);
}

// Choose a Life Form and apply its Effort bonus where required.
void chooseLifeForm(Player& player) {
    std::cout << "\nChoose your Life Form:\n"
              << "1. Human   (+1 INT, +1 CHA)\n"
              << "2. Dwarf   (+1 STR, +1 CON)\n"
              << "3. Elf     (+1 DEX, +1 CHA)\n"
              << "4. Torton  (+1 CON, +1 Magic Effort)\n"
              << "5. Gerblin (+1 DEX, +1 Gun Effort)\n";

    player.lifeForm = static_cast<LifeForm>(readInt("Selection: ", 1, 5));
    player.magicEffortBonus = (player.lifeForm == LifeForm::Torton) ? 1 : 0;
    player.gunEffortBonus = (player.lifeForm == LifeForm::Gerblin) ? 1 : 0;
}

// Choose the character role used for the story and character sheet.
void chooseCharacterType(Player& player) {
    std::cout << "\nChoose your Character Type:\n"
              << "1. Warrior\n2. Hunter\n3. Shadow\n"
              << "4. Bard\n5. Mage\n6. Priest\n";
    player.type = static_cast<CharacterType>(readInt("Selection: ", 1, 6));
}

// Save a short description of the character.
void chooseStory(Player& player) {
    std::cout << "\nDescribe your character in one sentence: ";
    std::getline(std::cin >> std::ws, player.story);
}

// Read a fixed number of stat values while requiring the correct total.
void distributeStatPoints(Player& player) {
    std::string line;
    while (true) {
        std::cout << "\nDistribute 6 STAT points in this order:\n"
                  << "STR DEX CON INT WIS CHA\n"
                  << "Example: 2 1 1 1 1 0\n> ";
        std::getline(std::cin, line);
        std::istringstream input(line);
        int str, dex, con, intel, wis, cha;
        std::string extra;

        if (!(input >> str >> dex >> con >> intel >> wis >> cha) || (input >> extra)) {
            std::cout << "Enter exactly six whole numbers.\n";
            continue;
        }
        if (str < 0 || dex < 0 || con < 0 || intel < 0 || wis < 0 || cha < 0 ||
            str + dex + con + intel + wis + cha != 6) {
            std::cout << "The six values must be nonnegative and add up to 6.\n";
            continue;
        }

        player.strength = str;
        player.dexterity = dex;
        player.constitution = con;
        player.intelligence = intel;
        player.wisdom = wis;
        player.charisma = cha;
        return;
    }
}

// Validate and assign exactly four Effort points across the four categories.
void distributeEffortPoints(Player& player) {
    std::string line;
    while (true) {
        std::cout << "\nDistribute 4 EFFORT points in this order:\n"
                  << "Basic Weapons/Tools Guns Magic/Energy\n"
                  << "Example: 0 3 0 1\n> ";
        std::getline(std::cin, line);
        std::istringstream input(line);
        int basic, weapons, guns, magic;
        std::string extra;

        if (!(input >> basic >> weapons >> guns >> magic) || (input >> extra)) {
            std::cout << "Enter exactly four whole numbers.\n";
            continue;
        }
        if (basic < 0 || weapons < 0 || guns < 0 || magic < 0 ||
            basic + weapons + guns + magic != 4) {
            std::cout << "The four values must be nonnegative and add up to 4.\n";
            continue;
        }

        player.basicEffort = basic;
        player.weaponsToolsEffort = weapons;
        player.gunsEffort = guns;
        player.magicEnergyEffort = magic;
        return;
    }
}

// Run character creation in the same order as the Players' Guide.
void createCharacter(Player& player) {
    std::cout << "\n========== CHARACTER CREATION ==========\n";
    chooseName(player);
    chooseLifeForm(player);
    chooseCharacterType(player);
    chooseStory(player);
    distributeStatPoints(player);
    distributeEffortPoints(player);
    std::cout << "\nCharacter created. Your adventure begins in Hal.\n";
}

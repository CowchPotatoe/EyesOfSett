#include "Player.hpp"
#include "Inventory.hpp"

#include <iostream>

// Return the stat bonuses provided by the player's Life Form.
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

// Determine the primary stat used for an attack.
// Include Life Form and equipped equipment bonuses.
int attackAbility(const Player& player) {

    StatBonuses race = getLifeFormBonuses(player);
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

    StatBonuses race = getLifeFormBonuses(player);
    StatBonuses equipment = getEquipmentBonuses(player);

    std::cout << "\n========== CHARACTER STATUS ==========\n"
              << "Name: " << player.name << "\n"
              << "HP: " << player.hp << "/" << player.maxHp << "\n"
              << "Starting Ability: " << player.startingAbility << "\n"
              << "Starting Loot: " << player.startingLoot << "\n";

    // Display the six stats.
    std::cout << "\nSTATS:\n";

    std::cout << "STR: "
              << getTotalStat(player.strength, race.strength,
                              equipment.strength)
              << " (" << player.strength + race.strength << ")\n";

    std::cout << "DEX: "
              << getTotalStat(player.dexterity, race.dexterity,
                              equipment.dexterity)
              << " (" << player.dexterity + race.dexterity << ")\n";

    std::cout << "CON: "
              << getTotalStat(player.constitution, race.constitution,
                              equipment.constitution)
              << " (" << player.constitution + race.constitution << ")\n";

    std::cout << "INT: "
              << getTotalStat(player.intelligence, race.intelligence,
                              equipment.intelligence)
              << " (" << player.intelligence + race.intelligence << ")\n";

    std::cout << "WIS: "
              << getTotalStat(player.wisdom, race.wisdom,
                              equipment.wisdom)
              << " (" << player.wisdom + race.wisdom << ")\n";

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

    // Display Defense using CON and equipped armor.
    std::cout << "\nDefense: " << calculateDefense(player) << "\n";

    std::cout << "======================================\n";
}
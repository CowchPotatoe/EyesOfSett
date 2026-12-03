#include "Player.hpp"

#include "CharacterTypes.hpp"

#include <algorithm>
#include <iostream>

// Return the fixed stat bonuses for the selected Alfheim Life Form.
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

// Combine the base stat, Life Form bonus, and carried gear bonus (maximum +10).
int getStat(const Player& player, Stat stat) {
    const StatBonuses life = getLifeFormBonuses(player);
    int base = 0;
    int lifeBonus = 0;

    switch (stat) {
        case Stat::Strength:
            base = player.strength;
            lifeBonus = life.strength;
            break;
        case Stat::Dexterity:
            base = player.dexterity;
            lifeBonus = life.dexterity;
            break;
        case Stat::Constitution:
            base = player.constitution;
            lifeBonus = life.constitution;
            break;
        case Stat::Intelligence:
            base = player.intelligence;
            lifeBonus = life.intelligence;
            break;
        case Stat::Wisdom:
            base = player.wisdom;
            lifeBonus = life.wisdom;
            break;
        case Stat::Charisma:
            base = player.charisma;
            lifeBonus = life.charisma;
            break;
        case Stat::None:
            return 0;
    }

    int lootBonus = 0;
    for (const Item& item : player.inventory.items) {
        if (item.statBonus == stat) {
            lootBonus += item.statBonusAmount * item.quantity;
        }
    }

    return std::min(10, base + lifeBonus + lootBonus);
}

// Defense is CON plus any bonus from the hero's Type (for example, the Warrior's Defender).
int getDefense(const Player& player) {
    const int bonus = typeInfo(player.type).defenseBonus;
    return std::min(10, getStat(player, Stat::Constitution) + bonus);
}

// Display character information only; Inventory has its own menu option.
void printPlayerStatus(const Player& player) {
    std::cout << "\n========== CHARACTER =========="
              << "\nName: " << player.name
              << "\nHP: " << player.hp << "/" << player.maxHp
              << "\nSTR: " << getStat(player, Stat::Strength)
              << "  DEX: " << getStat(player, Stat::Dexterity)
              << "  CON: " << getStat(player, Stat::Constitution)
              << "\nINT: " << getStat(player, Stat::Intelligence)
              << "  WIS: " << getStat(player, Stat::Wisdom)
              << "  CHA: " << getStat(player, Stat::Charisma)
              << "\nDefense: " << getDefense(player)
              << "\n===============================\n";

}

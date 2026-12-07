#include "Player.hpp"

#include "CharacterTypes.hpp"

#include <algorithm>
#include <iostream>

// Stats and Defense top out at 10.
const int kMaxStat = 10;

// Life Form stat bonuses:
//   Human:   +1 INT, +1 CHA      Dwarf:   +1 STR, +1 CON
//   Elf:     +1 DEX, +1 CHA      Torton:  +1 CON
//   Gerblin: +1 DEX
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

// The base value for a stat, before any bonuses.
int baseStat(const Player& player, Stat stat) {
    switch (stat) {
        case Stat::Strength:     return player.strength;
        case Stat::Dexterity:    return player.dexterity;
        case Stat::Constitution: return player.constitution;
        case Stat::Intelligence: return player.intelligence;
        case Stat::Wisdom:       return player.wisdom;
        case Stat::Charisma:     return player.charisma;
        case Stat::None:         break;
    }
    return 0;
}

// The Life Form bonus for one stat.
int lifeBonus(const StatBonuses& bonuses, Stat stat) {
    switch (stat) {
        case Stat::Strength:     return bonuses.strength;
        case Stat::Dexterity:    return bonuses.dexterity;
        case Stat::Constitution: return bonuses.constitution;
        case Stat::Intelligence: return bonuses.intelligence;
        case Stat::Wisdom:       return bonuses.wisdom;
        case Stat::Charisma:     return bonuses.charisma;
        case Stat::None:         break;
    }
    return 0;
}

int getStat(const Player& player, Stat stat) {
    if (stat == Stat::None) {
        return 0;
    }

    // Gear adds its bonus once per copy carried.
    int gearBonus = 0;
    for (const Item& item : player.inventory.items) {
        if (item.statBonus == stat) {
            gearBonus += item.statBonusAmount * item.quantity;
        }
    }

    const int total = baseStat(player, stat)
                    + lifeBonus(getLifeFormBonuses(player), stat)
                    + gearBonus;
    return std::min(kMaxStat, total);
}

int getDefense(const Player& player) {
    const int typeBonus = typeInfo(player.type).defenseBonus;
    return std::min(kMaxStat, getStat(player, Stat::Constitution) + typeBonus);
}

const char* statShortName(Stat stat) {
    switch (stat) {
        case Stat::Strength:     return "STR";
        case Stat::Dexterity:    return "DEX";
        case Stat::Constitution: return "CON";
        case Stat::Intelligence: return "INT";
        case Stat::Wisdom:       return "WIS";
        case Stat::Charisma:     return "CHA";
        case Stat::None:         break;
    }
    return "";
}

void printPlayerStatus(const Player& player) {
    std::cout << "\n========== CHARACTER ==========\n"
              << "Name: " << player.name << "\n"
              << "HP: " << player.hp << "/" << player.maxHp << "\n"
              << "STR: " << getStat(player, Stat::Strength)
              << "  DEX: " << getStat(player, Stat::Dexterity)
              << "  CON: " << getStat(player, Stat::Constitution) << "\n"
              << "INT: " << getStat(player, Stat::Intelligence)
              << "  WIS: " << getStat(player, Stat::Wisdom)
              << "  CHA: " << getStat(player, Stat::Charisma) << "\n"
              << "Defense: " << getDefense(player) << "\n"
              << "===============================\n";
}

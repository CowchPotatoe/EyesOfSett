#include "CharacterTypes.hpp"

#include "Dice.hpp"

#include <string>

// The six Types, in the same order as the CharacterType enum.
// Each entry follows the field order in TypeInfo (see the header).
const TypeInfo kTypes[] = {
    {"Warrior", "A disciplined swordfighter who stands their ground.",
     "Sword", Stat::Strength, false,
     "Defender", "+1 Defense, making you harder to hit.",
     Stat::None, 0,
     1, 0, 0,
     "Iron Crest", Stat::Strength,
     "The villagers' fear hardens your resolve. You keep a hand near your sword, ready to face "
      "whatever threatens Hal."},

    {"Hunter", "A skilled archer who relies on quick aim and sharp instincts.",
     "Shortbow", Stat::Dexterity, false,
     "Quick Draw", "+1 to weapon attack rolls.",
     Stat::None, 0,
     0, 1, 0,
     "Crystal Scope", Stat::Dexterity,
     "You study the square, looking for signs of danger. The villagers have little to offer "
      "beyond rumors of the poisoned well."},

    {"Shadow", "A quiet and calculating rogue who favors stealth.",
     "Dagger Kit", Stat::Dexterity, false,
     "Thief", "+2 on DEX checks, such as sneaking and dodging traps.",
     Stat::Dexterity, 2,
     0, 0, 0,
     "Pocket Cloak", Stat::Dexterity,
     "You remain near the edge of the crowd, listening carefully. Fragments of hushed "
      "conversations mention the central well, but nobody seems eager to speak."},

    {"Bard", "A quick-witted performer who knows the power of words.",
     "Rapier", Stat::Charisma, false,
     "Thespian", "+2 on CHA checks, especially when persuading others.",
     Stat::Charisma, 2,
     0, 0, 0,
     "Fine Instrument", Stat::Charisma,
     "You look for someone willing to talk, ready to ease their fears with a few well-chosen "
      "words. At the edge of the square, Lisette catches your attention."},

    {"Mage", "A student of arcane forces who turns knowledge into power.",
     "Arcane Staff", Stat::Intelligence, true,
     "Spell Scholar", "+2 on INT checks, such as solving puzzles and examining mechanisms.",
     Stat::Intelligence, 2,
     0, 0, 0,
     "Astral Grimoire", Stat::Intelligence,
     "The rumors of poisoned water draw your attention. You wonder whether magic is involved, but "
      "you have no evidence yet."},

    {"Priest", "A devoted healer who seeks to ease the suffering of others.",
     "Holy Mace", Stat::Wisdom, false,
     "Healer", "Bandages restore 1 additional HP.",
     Stat::None, 0,
     0, 0, 1,
     "Amber Beads", Stat::Wisdom,
     "The villagers' suffering weighs heavily on you. You resolve to find the source of the "
      "sickness and do what you can to help Hal."},
};

const TypeInfo& typeInfo(CharacterType type) {
    // The enum starts at 1, so subtract 1 to get the array index.
    return kTypes[static_cast<int>(type) - 1];
}

int abilityCheckBonus(const Player& player, Stat stat) {
    const TypeInfo& info = typeInfo(player.type);
    return (info.checkStat == stat) ? info.checkBonus : 0;
}

Stat attackStatFor(const Player& player) {
    return typeInfo(player.type).attackStat;
}

int rollWeaponDamage(const Player& player) {
    // Magic weapons roll D10 + Magic Effort. Other weapons roll D6 + Weapons & Tools Effort.
    if (typeInfo(player.type).usesMagic) {
        return rollD10() + player.magicEnergyEffort;
    }
    return rollD6() + player.weaponsToolsEffort;
}

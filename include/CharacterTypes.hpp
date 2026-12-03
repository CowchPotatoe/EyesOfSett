#ifndef CHARACTER_TYPES_HPP
#define CHARACTER_TYPES_HPP

#include "Player.hpp"

#include <string>

// Everything that makes one Type different from another: its starting weapon,
// starting ability, starting trinket, and a line of story when it arrives in Hal.
// Values follow the Alfheim Player's Guide, simplified for this terminal adventure.
struct TypeInfo {
    std::string name;         // Type name, e.g. "Warrior".
    std::string tagline;      // One-line description shown at character creation.
    std::string weaponName;   // Starting weapon, placed in the inventory.
    Stat attackStat;          // Stat used to hit with that weapon.
    bool usesMagic;           // true: damage is D10 + Magic Effort; false: D6 + Weapon/Tools Effort.
    std::string abilityName;  // Starting ability name.
    std::string abilityText;  // What the ability does in this game.
    Stat checkStat;           // Stat whose checks get the bonus below (Stat::None = no bonus).
    int checkBonus;           // Added to any check that uses checkStat.
    int defenseBonus;         // Added to Defense.
    int attackBonus;          // Added to weapon attack rolls.
    int healBonus;            // Added to each bandage's 1D4 healing.
    std::string lootName;     // Starting trinket, which gives +1 to lootStat while carried.
    Stat lootStat;
    std::string townNote;     // Story line shown when the hero arrives in Hal.
};

// Look up the data for a Type.
const TypeInfo& typeInfo(CharacterType type);

// Short stat label such as "STR" (used in roll messages).
const char* statShortName(Stat stat);

// Bonus the hero's Type adds to checks that use this stat (0 if none).
int abilityCheckBonus(const Player& player, Stat stat);

// The stat used when attacking with the hero's Type weapon.
Stat attackStatFor(const Player& player);

// Roll damage for the hero's Type weapon, including the matching Effort points.
int rollWeaponDamage(const Player& player);

#endif

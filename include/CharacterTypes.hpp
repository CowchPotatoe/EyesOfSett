#ifndef CHARACTER_TYPES_HPP
#define CHARACTER_TYPES_HPP

#include "Player.hpp"

#include <string>

// What makes one Type different from another. Values follow the Alfheim
// Player's Guide, simplified for this adventure.
struct TypeInfo {
    std::string name;
    std::string tagline;        // One-line description shown at creation.
    std::string weaponName;     // Starting weapon, placed in the inventory.
    Stat attackStat;            // Stat used to hit with the weapon.
    bool usesMagic;             // true: D10 + Magic Effort; false: D6 + Weapons Effort.
    std::string abilityName;
    std::string abilityText;
    Stat checkStat;             // Checks using this stat get checkBonus (Stat::None = none).
    int checkBonus;
    int defenseBonus;           // Added to Defense.
    int attackBonus;           // Added to weapon attack rolls.
    int healBonus;             // Added to each bandage's 1D4 healing.
    std::string lootName;       // Starting trinket.
    Stat lootStat;              // Stat the trinket gives +1 to while carried.
    std::string townNote;       // Story line shown on arrival in Hal.
};

// Data for a Type.
const TypeInfo& typeInfo(CharacterType type);

// Bonus the hero's Type adds to checks using this stat (0 if none).
int abilityCheckBonus(const Player& player, Stat stat);

// The stat used when attacking with the hero's weapon.
Stat attackStatFor(const Player& player);

// Damage roll for the hero's weapon, including the matching Effort.
int rollWeaponDamage(const Player& player);

#endif

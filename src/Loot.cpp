#include "Loot.hpp"

#include "CharacterTypes.hpp"
#include "Dice.hpp"
#include "Inventory.hpp"

#include <iostream>

namespace {

// Create one of the simple items that a Shambler might carry.
Item makeDrop(const std::string& name, Stat stat, int bonus) {
    Item item;
    item.name = name;
    item.type = ItemType::Trinket;
    item.statBonus = stat;
    item.statBonusAmount = bonus;
    return item;
}

} // namespace

// Every new hero starts with the weapon, one healing bandage, and the trinket of their Type.
void giveStartingGear(Player& player) {
    const TypeInfo& info = typeInfo(player.type);

    // The weapon is kept in the inventory; its attack stat is set in CharacterTypes.cpp.
    Item weapon;
    weapon.name = info.weaponName;
    weapon.type = ItemType::Weapon;
    addItem(player, weapon);

    // One bandage to start with, matching the drops found in the ruins.
    Item bandage;
    bandage.name = "Healing Bandage";
    bandage.type = ItemType::Consumable;
    bandage.healingAmount = 4;
    addItem(player, bandage);

    // The Type's trinket gives +1 to its stat while carried.
    Item trinket = makeDrop(info.lootName, info.lootStat, 1);
    addItem(player, trinket);
}

// Roll a D8 for a small, simple Shambler drop table.
// Bandages are common; three additional pieces of old gear grant +1 to a stat.
void rollShamblerLoot(Player& player) {
    const int drop = rollD8();
    std::cout << "\nYou search the remains of the Shambler...\n";

    switch (drop) {
        case 1:
        case 2:
        case 3: {
            Item bandage;
            bandage.name = "Healing Bandage";
            bandage.type = ItemType::Consumable;
            bandage.healingAmount = 4;
            addItem(player, bandage);
            break;
        }
        case 4: {
            Item charm = makeDrop("Mummy Charm", Stat::Wisdom, 1);
            if (addItem(player, charm)) {
                std::cout << "The charm gives you +1 WIS while you carry it.\n";
            }
            break;
        }
        case 5: {
            Item bracer = makeDrop("Bone Bracer", Stat::Strength, 1);
            if (addItem(player, bracer)) {
                std::cout << "The bracer gives you +1 STR while you carry it.\n";
            }
            break;
        }
        case 6: {
            Item boots = makeDrop("Dust-Wrapped Boots", Stat::Dexterity, 1);
            if (addItem(player, boots)) {
                std::cout << "The boots give you +1 DEX while you carry them.\n";
            }
            break;
        }
        case 7: {
            Item pendant = makeDrop("Scarab Pendant", Stat::Constitution, 1);
            if (addItem(player, pendant)) {
                std::cout << "The pendant gives you +1 CON while you carry it.\n";
            }
            break;
        }
        default:
            std::cout << "The Shambler has nothing useful.\n";
            break;
    }
}

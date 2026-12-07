#include "Loot.hpp"

#include "CharacterTypes.hpp"
#include "Dice.hpp"
#include "Inventory.hpp"

#include <iostream>
#include <string>

// Gear or a trinket that gives +1 to a stat while you carry it.
Item makeGear(const std::string& name, Stat stat, int bonus) {
    Item item;
    item.name = name;
    item.type = ItemType::Trinket;
    item.statBonus = stat;
    item.statBonusAmount = bonus;
    return item;
}

Item makeBandage() {
    Item bandage;
    bandage.name = kHealingBandage;
    bandage.type = ItemType::Consumable;
    return bandage;
}

void giveStartingGear(Player& player) {
    const TypeInfo& info = typeInfo(player.type);

    Item weapon;
    weapon.name = info.weaponName;
    weapon.type = ItemType::Weapon;
    addItem(player, weapon);

    addItem(player, makeBandage());
    addItem(player, makeGear(info.lootName, info.lootStat, 1));
}

// Each Shambler drops one thing. Bandages are the most likely.
void rollShamblerLoot(Player& player) {
    const int drop = rollD8();
    std::cout << "\nYou search the remains of the Shambler...\n";

    switch (drop) {
        case 1:
        case 2:
        case 3:
            addItem(player, makeBandage());
            break;
        case 4:
            if (addItem(player, makeGear("Mummy Charm", Stat::Wisdom, 1))) {
                std::cout << "The charm gives you +1 WIS while you carry it.\n";
            }
            break;
        case 5:
            if (addItem(player, makeGear("Bone Bracer", Stat::Strength, 1))) {
                std::cout << "The bracer gives you +1 STR while you carry it.\n";
            }
            break;
        case 6:
            if (addItem(player, makeGear("Dust-Wrapped Boots", Stat::Dexterity, 1))) {
                std::cout << "The boots give you +1 DEX while you carry them.\n";
            }
            break;
        case 7:
            if (addItem(player, makeGear("Scarab Pendant", Stat::Constitution, 1))) {
                std::cout << "The pendant gives you +1 CON while you carry it.\n";
            }
            break;
        default:
            std::cout << "The Shambler has nothing useful.\n";
            break;
    }
}

#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <string>
#include <vector>

// Life Forms and Character Types from the Alfheim Players' Guide.
enum class LifeForm { Human = 1, Dwarf, Elf, Torton, Gerblin };
enum class CharacterType { Warrior = 1, Hunter, Shadow, Bard, Mage, Priest };

enum class Stat { None, Strength, Dexterity, Constitution, Intelligence, Wisdom, Charisma };
enum class ItemType { Weapon, Consumable, Trinket };

struct StatBonuses {
    int strength = 0;
    int dexterity = 0;
    int constitution = 0;
    int intelligence = 0;
    int wisdom = 0;
    int charisma = 0;
};

// Items are deliberately simple: a name and one small effect.
struct Item {
    std::string name;
    ItemType type = ItemType::Trinket;
    int healingAmount = 0;
    Stat statBonus = Stat::None;
    int statBonusAmount = 0;
    int quantity = 1;
};

struct Inventory {
    std::vector<Item> items;
    int maxItems = 10;
};

struct Player {
    std::string name;
    std::string story;
    LifeForm lifeForm = LifeForm::Human;
    CharacterType type = CharacterType::Warrior;

    // Six base stats. Life Form and loot bonuses are added by getStat().
    int strength = 0;
    int dexterity = 0;
    int constitution = 0;
    int intelligence = 0;
    int wisdom = 0;
    int charisma = 0;

    // Effort points assigned during character creation.
    int basicEffort = 0;
    int weaponsToolsEffort = 0;
    int gunsEffort = 0;
    int magicEnergyEffort = 0;

    // Life Form Effort bonuses.
    int gunEffortBonus = 0;
    int magicEffortBonus = 0;

    int hp = 10;
    int maxHp = 10;
    bool offeredBlood = false;
    Inventory inventory;
};

StatBonuses getLifeFormBonuses(const Player& player);
int getStat(const Player& player, Stat stat);
int getDefense(const Player& player);
void printPlayerStatus(const Player& player);

#endif

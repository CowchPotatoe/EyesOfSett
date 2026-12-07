#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <string>
#include <vector>

enum class LifeForm { Human = 1, Dwarf, Elf, Torton, Gerblin };
enum class CharacterType { Warrior = 1, Hunter, Shadow, Bard, Mage, Priest };

enum class Stat { None, Strength, Dexterity, Constitution, Intelligence, Wisdom, Charisma };
enum class ItemType { Weapon, Consumable, Trinket };

// Bonus to each stat, used for Life Forms.
struct StatBonuses {
    int strength = 0;
    int dexterity = 0;
    int constitution = 0;
    int intelligence = 0;
    int wisdom = 0;
    int charisma = 0;
};

// Items are kept simple: a name, a type, and at most one stat bonus.
struct Item {
    std::string name;
    ItemType type = ItemType::Trinket;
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

    // Base stats, chosen during character creation.
    int strength = 0;
    int dexterity = 0;
    int constitution = 0;
    int intelligence = 0;
    int wisdom = 0;
    int charisma = 0;

    // Effort points chosen during character creation.
    int basicEffort = 0;
    int weaponsToolsEffort = 0;
    int gunsEffort = 0;
    int magicEnergyEffort = 0;

    // Effort bonuses from the Life Form.
    int gunEffortBonus = 0;
    int magicEffortBonus = 0;

    int hp = 10;
    int maxHp = 10;
    bool offeredBlood = false;
    Inventory inventory;
};

// Stat bonuses from the chosen Life Form.
StatBonuses getLifeFormBonuses(const Player& player);

// Final value of a stat: base, plus Life Form, plus carried gear (capped at 10).
int getStat(const Player& player, Stat stat);

// Defense is Constitution plus any Type bonus (capped at 10).
int getDefense(const Player& player);

// Short label such as "STR".
const char* statShortName(Stat stat);

// Print the character sheet.
void printPlayerStatus(const Player& player);

#endif

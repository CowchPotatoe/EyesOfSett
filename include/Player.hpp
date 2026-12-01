#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <string>
#include <vector>

// The five available Life Forms.
enum class LifeForm {
    Human = 1,
    Dwarf,
    Elf,
    Torton,
    Gerblin
};

// The six available Character Types.
enum class CharacterType {
    Warrior = 1,
    Hunter,
    Shadow,
    Bard,
    Mage,
    Priest
};

// Stores stat bonuses provided by equipped equipment.
struct StatBonuses {
    int strength = 0;
    int dexterity = 0;
    int constitution = 0;
    int intelligence = 0;
    int wisdom = 0;
    int charisma = 0;
};

// Different categories of items.
enum class ItemType {
    Weapon,
    Armor,
    Accessory,
    Consumable,
    Tool,
    Other
};

// Stores information about one inventory item.
struct Item {
    std::string name;
    ItemType type = ItemType::Other;
    // Stat bonuses only apply while the item is equipped.
    StatBonuses bonuses;
    // Separate Defense bonus provided by armor.
    int defenseBonus = 0;
    // Quantity is useful for stackable items like bandages.
    int quantity = 1;
};

// Stores the player's carried and equipped items.
struct Inventory {
    std::vector<Item> carried;
    std::vector<Item> equipped;
    // Maximum number of items in each section.
    int maxCarried = 10;
    int maxEquipped = 10;
};

// Stores the player's character information.
struct Player {
    // Basic character information.
    std::string name;
    LifeForm lifeForm = LifeForm::Human;
    CharacterType type = CharacterType::Warrior;
    std::string story;

    // Base stats.
    // The player distributes 6 points among these six stats.
    // Life Form and equipment bonuses are calculated separately.
    int strength = 0;
    int dexterity = 0;
    int constitution = 0;
    int intelligence = 0;
    int wisdom = 0;
    int charisma = 0;
    // The player's carried and equipped items.
    Inventory inventory;
    // Character resources.
    int hp = 10;
    int maxHp = 10;
    // Defense is CON plus equipped armor, up to +10.
    int defense = 0;
    // Additional Effort bonuses from the player's Life Form.
    int magicEffortBonus = 0;
    int gunEffortBonus = 0;
    
    // Starting choices based on Character Type.
    std::string startingAbility;
    std::string startingLoot;

    // Four Effort types.
    // The player distributes 4 points among these categories.
    int basicEffort = 0;
    int weaponsToolsEffort = 0;
    int gunsEffort = 0;
    int magicEnergyEffort = 0;
};

// Calculate bonuses provided by a Life Form.
StatBonuses getLifeFormBonuses(const Player& player);

// Calculate a stat using its base, Life Form, and equipment bonuses.
int getTotalStat(int startingStat, int lifeFormBonus, int equipmentBonus);

// Character creation.
void chooseLifeForm(Player& player);
void chooseCharacterType(Player& player);
void chooseStory(Player& player);
void distributeStatPoints(Player& player);
void distributeEffortPoints(Player& player);

// Display character information and current stats.
void printPlayerStatus(const Player& player);

// Calculate the player's primary attack stat.
int attackAbility(const Player& player);

#endif // PLAYER_HPP

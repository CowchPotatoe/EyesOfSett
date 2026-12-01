#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <string>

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

// Stores bonuses from equipment.
// These bonuses are added on top of the character's other stats.
struct StatBonuses {
    int strength = 0;
    int dexterity = 0;
    int constitution = 0;
    int intelligence = 0;
    int wisdom = 0;
    int charisma = 0;
};

// Stores the player's character information.
struct Player {
    // Basic character information.
    std::string name;
    LifeForm lifeForm = LifeForm::Human;
    CharacterType type = CharacterType::Warrior;
    std::string story;

    // Starting stats. Every stat begins at 10.
    // The player distributes 6 additional points during creation.
    int strength = 10;
    int dexterity = 10;
    int constitution = 10;
    int intelligence = 10;
    int wisdom = 10;
    int charisma = 10;

    // Bonuses provided by currently equipped items.
    StatBonuses equipment;

    // Character resources.
    int hp = 10;
    int maxHp = 10;

    // Additional bonuses from Life Forms.
    // Tortons receive +1 Magic Effort.
    // Gerblins receive +1 Gun Effort.
    int magicEffortBonus = 0;
    int gunEffortBonus = 0;

    // Starting choices based on Character Type.
    std::string startingAbility;
    std::string startingLoot;
};

// Character creation.
void chooseLifeForm(Player& player);
void chooseCharacterType(Player& player);
void chooseStory(Player& player);
void distributeStatPoints(Player& player);

// Display character information and current stats.
void printPlayerStatus(const Player& player);

// Return the main stat used for the character's attack.
int attackAbility(const Player& player);

#endif // PLAYER_HPP

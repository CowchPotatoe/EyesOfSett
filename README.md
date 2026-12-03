# Eyes of Sett - Simple Story RPG

A small, single-hero terminal adventure inspired by the *Eyes of Sett* one-shot.
The game keeps the story short and the code split into small, commented files.

## Build

You need a C++17 compiler and CMake.

```bash
cmake -S . -B build
cmake --build build
./build/EyesOfSett
```

On Windows, run `build\\Debug\\EyesOfSett.exe` or `build\\Release\\EyesOfSett.exe`,
depending on your CMake generator.

## Story flow

1. Create a hero and receive a sword.
2. Arrive in Hal. Choose to investigate the poisoned well (once) or talk to Lisette.
3. Talking to Lisette makes a Charisma check that determines how much she reveals.
4. Lisette points you west toward the ruins.
5. Fight D4 Shamblers. Choose to loot, explore immediately, or quit.
6. Shambler loot can include healing bandages and small stat-boosting gear.
7. Find the secret entrance and enter the Hall of Sacrifice.
8. Avoid the arrow trap, then open the door with blood, STR, or INT.
9. In the Lapis Maze, try DEX stealth or an INT distraction. A failed first attempt
   still allows the other approach before combat becomes unavoidable.
10. Enter the tomb and fight Sarvas.

## Menus

Every story and combat menu lists its main choices first, followed by `Stats`
and `Inventory`. Stats and Inventory return to the same menu when you press Enter.
Inventory lets the hero type `1` to use a Healing Bandage when hurt. Using a
bandage from Inventory during combat spends the hero's turn.

In combat, each living enemy has its own numbered entry, such as
`Attack Shambler 2 (1 HP)`, so you pick a target in the same menu as the attack.

## Simple rules

- Checks use D20 + the relevant stat against the target.
- Weapon attacks use the hero's Type weapon and stat (for example STR for the Sword, INT for the Arcane Staff). Damage is D6 + Weapon/Tools Effort, or D10 + Magic Effort for the Staff.
- A natural 1 always misses. A natural 20 always hits and adds a D12 of Ultimate Effort.
- Enemies attack against 10 + the hero's Defense.
- Only one enemy attacks per round, rotating between surviving enemies.
- Enemy damage is capped at 2 per hit to keep the solo adventure manageable.
- A Healing Bandage restores 1D4 HP.
- Loot gear grants a simple +1 stat bonus while carried.
- Offering 3 HP in the Hall of Sacrifice grants Ultimate Effort against Sarvas.
- Sarvas has 18 HP and deals no more than 2 damage per hit in this solo version.

## Character types

Each Type starts with a weapon, one ability, a trinket, and a story line on arrival in Hal.
The ability is a simplified version of the Player's Guide starting ability.

| Type    | Weapon       | Attacks with | Ability (simplified)                 | Starting trinket   |
|---------|--------------|--------------|--------------------------------------|--------------------|
| Warrior | Sword        | STR          | Defender: +1 Defense                 | Weapon Gem (+1 STR)  |
| Hunter  | Shortbow     | DEX          | Quick Draw: +1 to attack rolls       | Crystal Scope (+1 DEX) |
| Shadow  | Dagger Kit   | DEX          | Thief: +2 on DEX checks              | Pocket Cloak (+1 DEX)  |
| Bard    | Rapier       | CHA          | Thespian: +2 on CHA checks           | Fine Instrument (+1 CHA) |
| Mage    | Arcane Staff | INT          | Spell Scholar: +2 on INT checks      | Astral Grimoire (+1 INT) |
| Priest  | Holy Mace    | WIS          | Healer: bandages heal 1 extra HP     | Amber Beads (+1 WIS)   |

Type data lives in `src/CharacterTypes.cpp`. To change a Type, edit its entry there.

## Project layout

The original ASCII art, character creation, dice, enemy, input, inventory, and
player files remain the foundation. Type data is kept in `CharacterTypes.cpp`. The story, combat, loot, and menu behavior
are kept in separate files. Every C++ source and header file is under 500 lines.

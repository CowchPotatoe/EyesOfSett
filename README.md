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
- Sword attacks use D20 + STR to hit, then roll D6 + Weapon/Tools Effort for damage.
- A natural 1 always misses. A natural 20 always hits and adds a D12 of Ultimate Effort.
- Enemies attack against 10 + the hero's Defense.
- Only one enemy attacks per round, rotating between surviving enemies.
- Enemy damage is capped at 2 per hit to keep the solo adventure manageable.
- A Healing Bandage restores 1D4 HP.
- Loot gear grants a simple +1 stat bonus while carried.
- Offering 3 HP in the Hall of Sacrifice grants Ultimate Effort against Sarvas.
- Sarvas has 18 HP and deals no more than 2 damage per hit in this solo version.

## Project layout

The original ASCII art, character creation, dice, enemy, input, inventory, and
player files remain the foundation. The story, combat, loot, and menu behavior
are kept in separate files. Every C++ source and header file is under 500 lines.

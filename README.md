# Eyes of Sett

A small, single-hero text adventure for the terminal. You make a character,
walk into the poisoned town of Hal, go down into the ruins, and try to stop the
serpent Sarvas before the water is ruined for good.

The story is short. The code is split into small files so you can find things
quickly.

This was made as a project for **HON 410 - Roll the Dice: Tabletop Games from Monopoly to Monsters**. 

## Building

You need a C++17 compiler and CMake.

```bash
cmake -S . -B build
cmake --build build
./build/EyesOfSett
```

On Windows with Visual Studio, CMake puts the program in a folder named after
your build type, so you'll find it at `build\Debug\EyesOfSett.exe` or
`build\Release\EyesOfSett.exe`.

If the input stream ends (for example, you press Ctrl-D or pipe in a short
file), the game prints a short message and exits instead of looping.

## How a playthrough goes

1. **Make your hero.** Pick a name, a Life Form, a Type, and write a one-line
   story. Then spread six Stat points and four Effort points.
2. **Hal.** Look into the poisoned well if you like, then talk to Lisette. Her
   Charisma check decides how much she tells you.
3. **The ruins.** D4 Shamblers come out of the mist. Defeat them, then loot the
   bodies, explore right away, or quit.
4. **The secret passage.** After the ruins, you search the stones for a hidden
   entrance. You can go in or turn back.
5. **The Hall of Sacrifice.** An arrow trap fires as you enter. Then you need to
   open the sealed door: offer blood, force it with STR, or study it with INT.
6. **The Lapis Maze.** You can sneak past (DEX), lure the creatures away (INT),
   or fight. If your first try fails, you get one more chance with the other
   method before the fight starts.
7. **The tomb.** Sarvas is waiting. Defeat him to end the story.

Every menu lists the story or combat choices first, then `Stats` and
`Inventory`. Stats and Inventory always bring you back to the same menu.

## Source files

Each file has one job. If you want to change something, start with the file
that does it.

| File | What it does |
|------|--------------|
| `src/main.cpp` | Seeds the random number generator and starts the game. |
| `src/Game.cpp` | Runs the adventure in order and picks the ending text. |
| `src/Scenes.hpp` | Lists the four story scenes the game flow calls. |
| `src/Town.cpp` | The village of Hal: the well and the Lisette conversation. |
| `src/Dungeon.cpp` | The ruins, the Hall of Sacrifice, and the Lapis Maze. |
| `src/Combat.cpp` | Player and enemy attacks, turn order, and the Sarvas fight. |
| `src/Enemy.cpp` | Builds the Shambler, Grave Slime, and Sarvas with their numbers. |
| `src/characterCreation.cpp` | The creation screens: name, Life Form, Type, story, and points. |
| `src/CharacterTypes.cpp` | The table of the six Types and their bonus helpers. |
| `src/Player.cpp` | Life Form bonuses, stat and Defense math, and the character sheet. |
| `src/Inventory.cpp` | Adding, removing, and using items, and the Inventory screen. |
| `src/Loot.cpp` | Starting gear and the Shambler loot table. |
| `src/GameUtils.cpp` | The stat check, the numbered game menu, and the ending screen. |
| `src/Input.cpp` | Reads numbers, Y/N answers, and Enter pauses. Clears the screen. |
| `src/Dice.cpp` | The dice rolls: `rollD4()` through `rollD20()`. |
| `src/AsciiArt.cpp` | The text pictures for the title, characters, places, and enemies. |
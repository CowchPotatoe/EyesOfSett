#include "Dice.hpp"

#include <cstdlib>
#include <ctime>

// Roll a die with the specified number of sides.
int rollDie(int sides) {

    // Generate a random number between 1 and the number of sides.
    return (rand() % sides) + 1;
}

// Roll a D4.
int rollD4() {
    return rollDie(4);
}

// Roll a D6.
int rollD6() {
    return rollDie(6);
}

// Roll a D8.
int rollD8() {
    return rollDie(8);
}

// Roll a D10.
int rollD10() {
    return rollDie(10);
}

// Roll a D12.
int rollD12() {
    return rollDie(12);
}

// Roll a D20.
int rollD20() {
    return rollDie(20);
}
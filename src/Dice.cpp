#include "Dice.hpp"

#include <cstdlib>

int rollDie(int sides) {
    if (sides < 1) {
        return 0;
    }
    return (std::rand() % sides) + 1;
}

int rollD4() {
    return rollDie(4);
}

int rollD6() {
    return rollDie(6);
}

int rollD8() {
    return rollDie(8);
}

int rollD10() {
    return rollDie(10);
}

int rollD12() {
    return rollDie(12);
}

int rollD20() {
    return rollDie(20);
}

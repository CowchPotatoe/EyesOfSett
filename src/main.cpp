#include "Game.hpp"

#include <cstdlib>
#include <ctime>

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    runGame();
    return 0;
}

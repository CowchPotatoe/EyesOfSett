#include "Input.hpp"

#include <iostream>
#include <limits>

// Keep asking until the player enters a valid number.
int readInt(const std::string& prompt, int minimum, int maximum) {
    int value;
    while (true) {
        std::cout << prompt;
        // Check that the input is a valid number within the range.
        if (std::cin >> value && value >= minimum && value <= maximum) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        // Clear invalid input before asking again.
        std::cout << "Enter a number from " << minimum << " to " << maximum << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// Read yes or no. Pressing Enter defaults to yes.
bool readYesNo(const std::string& prompt) {
    std::string answer;
    std::cout << prompt << " Yes/No: ";
    std::getline(std::cin, answer);
    // Empty input means yes.
    if (answer.empty() || answer == "y" || answer == "Y" ||
        answer == "yes" || answer == "Yes" || answer == "YES") {
        return true;
    }
    return false;
}

// Wait for the player to press Enter.
void pauseForEnter() {
    std::cout << "\nPress Enter to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Clear the terminal using ANSI escape codes.
void clearScreen() {
    std::cout << "\033[2J\033[H";
}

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

// Read yes or no. Pressing Enter defaults to Yes.
bool readYesNo(const std::string& prompt) {
    std::string answer;

    while (true) {
        std::cout << prompt << " [Y/n]: ";
        std::getline(std::cin, answer);

        // An empty answer means Yes, making the default quick and convenient.
        if (answer.empty() || answer == "y" || answer == "Y" ||
            answer == "yes" || answer == "Yes" || answer == "YES") {
            return true;
        }

        if (answer == "n" || answer == "N" ||
            answer == "no" || answer == "No" || answer == "NO") {
            return false;
        }

        std::cout << "Please enter Y or N. Press Enter for Yes.\n";
    }
}

// Wait for the player to press Enter.
void pauseForEnter(const std::string& message) {
    std::cout << "\n" << message;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Clear the terminal using ANSI escape codes.
void clearScreen() {
    std::cout << "\033[2J\033[H";
}

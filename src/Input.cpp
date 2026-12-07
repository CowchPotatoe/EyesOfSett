#include "Input.hpp"

#include <cstdlib>
#include <iostream>
#include <limits>

// Skip the rest of the current line.
void discardLine() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int readInt(const std::string& prompt, int minimum, int maximum) {
    while (true) {
        std::cout << prompt;

        int value = 0;
        if (std::cin >> value) {
            discardLine();
            if (value >= minimum && value <= maximum) {
                return value;
            }
        } else if (std::cin.eof()) {
            // Input is closed (Ctrl-D, or piped input ran out). There is no way
            // to answer, so quit instead of asking forever.
            std::cout << "\nNo more input. Exiting.\n";
            std::exit(0);
        } else {
            std::cin.clear();
            discardLine();
        }

        std::cout << "Enter a number from " << minimum << " to " << maximum << ".\n";
    }
}

// The usual ways of typing yes and no.
bool isYes(const std::string& answer) {
    return answer.empty() || answer == "y" || answer == "Y" ||
           answer == "yes" || answer == "Yes" || answer == "YES";
}

bool isNo(const std::string& answer) {
    return answer == "n" || answer == "N" ||
           answer == "no" || answer == "No" || answer == "NO";
}

bool readYesNo(const std::string& prompt) {
    while (true) {
        std::cout << prompt << " [Y/n]: ";

        std::string answer;
        std::getline(std::cin, answer);

        if (isYes(answer)) {
            return true;
        }
        if (isNo(answer)) {
            return false;
        }
        std::cout << "Please enter Y or N. Press Enter for Yes.\n";
    }
}

void pauseForEnter(const std::string& message) {
    std::cout << "\n" << message;
    discardLine();
}

void clearScreen() {
    // ANSI escape codes: clear the screen and move the cursor to the top.
    std::cout << "\033[2J\033[H";
}

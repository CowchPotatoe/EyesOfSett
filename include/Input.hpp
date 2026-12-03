#ifndef INPUT_HPP
#define INPUT_HPP

#include <string>

// Read a number within the given range.
int readInt(const std::string& prompt, int minimum, int maximum);
// Read a yes/no answer. Enter defaults to yes.
bool readYesNo(const std::string& prompt);
// Wait for the player to press Enter. The message can be changed, e.g. to
// "Press Enter to return to the menu...".
void pauseForEnter(const std::string& message = "Press Enter to continue...");
// Clear the terminal screen.
void clearScreen();

#endif

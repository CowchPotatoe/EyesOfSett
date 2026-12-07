#ifndef INPUT_HPP
#define INPUT_HPP

#include <string>

// Read a whole number from minimum to maximum. Keeps asking until valid.
int readInt(const std::string& prompt, int minimum, int maximum);

// Read Y or N. Enter means yes.
bool readYesNo(const std::string& prompt);

// Wait for Enter.
void pauseForEnter(const std::string& message = "Press Enter to continue...");

// Clear the screen.
void clearScreen();

#endif

#include "WitcherTracker.h"
#include <iostream>
#include <string>

/// @brief Entry point of the Witcher Tracker program.
/// 
/// This function sets up a `WitcherTracker` object and continuously prompts the user
/// for commands via standard input. The loop processes user input until "Exit" is entered
/// or an input failure occurs. Commands are delegated to the `WitcherTracker::processCommand` method.
/// 
/// @return int Returns 0 upon normal program termination.
int main() {
    WitcherTracker tracker;      // Main tracker object responsible for command handling
    std::string input;           // Stores user input

    while (true) {
        std::cout << ">> ";      // Prompt symbol
        std::cout.flush();       // Ensure prompt is displayed immediately

        // Read a full line of input
        if (!std::getline(std::cin, input)) {
            break;               // Break on input failure (e.g., EOF or I/O error)
        }

        if (input == "Exit") {
            break;               // Gracefully exit the loop on "Exit"
        }

        if (input.empty()) {
            std::cout << "INVALID\n";  // Reject empty input as invalid
            continue;
        }

        // Pass command to the WitcherTracker for processing
        tracker.processCommand(input);
    }

    return 0;
}

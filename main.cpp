#include "GroceryTracker.h"
#include <iostream>
#include <sstream>
#include <string>

void PrintMenu() {
    std::cout << "\n=== Corner Grocer ===\n"
              << "1. Search for an item\n"
              << "2. Display all frequencies\n"
              << "3. Display purchase histogram\n"
              << "4. Exit\n"
              << "Choose an option: ";
}

int main() {
    GroceryTracker tracker;
    // Load and back up the data before displaying the menu.
    if (!tracker.LoadPurchases("CS210_Project_Three_Input_File.txt")) {
        std::cerr << "Error: Unable to read purchase data. Check the input file.\n";
        return 1;
    }
    if (!tracker.SaveBackup("frequency.dat")) {
        std::cerr << "Error: Unable to create frequency.dat.\n";
        return 1;
    }
    std::cout << "Purchase data loaded. Backup saved to frequency.dat.\n";
    std::string line;
    while (true) {
        PrintMenu();
        if (!std::getline(std::cin, line)) break;
        std::istringstream menuInput(line);
        int choice;
        char extra;
        // Reject nonnumeric input, trailing characters, and invalid options.
        if (!(menuInput >> choice) || (menuInput >> extra) || choice < 1 || choice > 4) {
            std::cout << "Invalid option. Enter a number from 1 to 4.\n";
            continue;
        }
        switch (choice) {
        case 1: {
            std::cout << "Enter item name: ";
            if (!std::getline(std::cin, line)) return 0;
            std::istringstream itemInput(line);
            std::string item, extraWord;
            if (!(itemInput >> item) || (itemInput >> extraWord)) {
                std::cout << "Enter one item name.\n";
                break;
            }
            std::cout << item << " was purchased " << tracker.GetFrequency(item) << " time(s).\n";
            break;
        }
        case 2: tracker.PrintFrequencies(); break;
        case 3: tracker.PrintHistogram(); break;
        case 4: std::cout << "Goodbye!\n"; return 0;
        }
    }
    return 0;
}

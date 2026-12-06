#include <iostream>
#include <cstdlib>
#include <ctime>
#include <limits>
#include "Ark.h"

using namespace std;

int main() {
    // Seed random number generator for newborn gender and monthly hazards
    srand(static_cast<unsigned int>(time(0)));

    Ark ark;
    int choice = 0;

    cout << "------------------\n";
    cout << "NOAH'S ARK Game \n";
    cout << "------------------\n";
    cout << "Goal: Survive 36 months with all 6 species alive\n";
    cout << "and capable of reproducing (Max Capacity: 50).\n\n";

    while (!ark.isGameOver() && !ark.isGameWon()) {
        cout << "You've been on the ark for " << ark.getCurrentMonth() << " months. Would you like to:\n";
        cout << "1 - Let another month pass\n";
        cout << "2 - Check inventory\n";
        cout << "3 - Save game\n";
        cout << "4 - Load game\n";
        cout << "5 - Quit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nPlease enter a number between 1 and 5.\n\n";
            continue;
        }

        switch (choice) {
        case 1:
            ark.advanceMonth();
            cout << "\n";
            break;

        case 2:
            ark.displayInventory();
            break;

        case 3:
            if (ark.saveGame()) {
                cout << "\nGame saved.\n\n";
            }
            else {
                cout << "\nERROR: Could not save the game file.\n\n";
            }
            break;

        case 4:
            if (ark.loadGame()) {
                cout << "\nGame restored from 'ark_save.txt'.\n\n";
            }
            else {
                cout << "\nERROR: No valid save file found ('ark_save.txt').\n\n";
            }
            break;

        case 5:
            cout << "\nGoodbye!\n";
            return 0;

        default:
            cout << "\nPlease choose between 1 and 5.\n\n";
            break;
        }
    }

    // Display final win or game over message
    cout << "\n---\n";
    cout << ark.getEndReason() << "\n";
    cout << "---\n";
    ark.displayInventory();

    return 0;
}
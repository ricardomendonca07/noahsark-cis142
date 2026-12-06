#ifndef ARK_H
#define ARK_H

#include <vector>
#include <string>
#include "Animal.h"

using namespace std;

class Ark {
private:
    vector<Animal*> animals;
    int currentMonth;
    bool gameOver;
    bool gameWon;
    string endReason;

    static const int MAX_CAPACITY = 50;
    static const int TARGET_MONTH = 36;
    static const int MONTHLY_HAZARD_CHANCE = 4; // 4% monthly chance of illness or accident

    // Helper methods
    void clearAnimals();
    Animal* createAnimalBySpecies(const string& species, const string& gender, int age) const;
    bool hasMaleOfSpecies(const string& species) const;
    string getRandomDeathCause() const;
    void evaluateGameStatus();

public:
    Ark();
    ~Ark();

    // Initializes the ark at month 0 with 12 animals (1 male, 1 female of each species)
    void initializeArk();

    // Advances simulation by 1 month (aging, deaths, births, win/loss check)
    void advanceMonth();

    // Displays every animal and the statistical summary
    void displayInventory() const;
    void displayStatisticalSummary() const;

    // Save and Load game state to/from a text file
    bool saveGame(const string& filename = "ark_save.txt") const;
    bool loadGame(const string& filename = "ark_save.txt");

    // Getters for game loop control
    int getCurrentMonth() const;
    bool isGameOver() const;
    bool isGameWon() const;
    string getEndReason() const;
};

#endif

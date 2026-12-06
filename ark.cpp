#include "Ark.h"
#include <iostream>
#include <fstream>
#include <iomanip>

Ark::Ark() : currentMonth(0), gameOver(false), gameWon(false), endReason("") {
    initializeArk();
}

Ark::~Ark() {
    clearAnimals();
}

void Ark::clearAnimals() {
    for (Animal* animal : animals) {
        delete animal;
    }
    animals.clear();
}

void Ark::initializeArk() {
    clearAnimals();
    currentMonth = 0;
    gameOver = false;
    gameWon = false;
    endReason = "";

    // Start with 2 animals of each of the 6 species (1 male, 1 female), all 0 months old
    animals.push_back(new Cat("male", 0));
    animals.push_back(new Cat("female", 0));

    animals.push_back(new Dog("male", 0));
    animals.push_back(new Dog("female", 0)) ;

    animals.push_back(new Eagle("male", 0));
    animals.push_back(new Eagle("female", 0));

    animals.push_back(new Parakeet("male", 0));
    animals.push_back(new Parakeet("female", 0));

    animals.push_back(new Goldfish("male", 0));
    animals.push_back(new Goldfish("female", 0));

    animals.push_back(new Shark("male", 0));
    animals.push_back(new Shark("female", 0));
}

Animal* Ark::createAnimalBySpecies(const string& species, const string& gender, int age) const {
    if (species == "cat") return new Cat(gender, age);
    if (species == "dog") return new Dog(gender, age);
    if (species == "eagle") return new Eagle(gender, age);
    if (species == "parakeet")  return new Parakeet(gender, age);
    if (species == "goldfish") return new Goldfish(gender, age);
    if (species == "shark") return new Shark(gender, age);
    return nullptr;
}

bool Ark::hasMaleOfSpecies(const string& species) const {
    for (const Animal* animal : animals) {
        if (animal->getSpecies() == species && animal->getGender() == "male") {
            return true;
        }
    }
    return false;
}

string Ark::getRandomDeathCause() const {
    // 3 types of illnesses and 3 types of accidents
    const string causes[6] = {
        "illness: fever",
        "illness: respiratory problem",
        "illness: contaminated water",
        "accident: died during a storm",
        "accident: crushed by objects in the ark",
        "accident: fell from a platform"
    };
    return causes[rand() % 6];
}

void Ark::advanceMonth() {
    if (gameOver || gameWon) return;

    currentMonth++;
    cout << "\n--- Month " << currentMonth << " Report ---\n";

    // 1. Age all animals by 1 month and check for deaths (only after first breeding cycle)
    vector<Animal*> survivors;
    int deathCount = 0;

    for (Animal* animal : animals) {
        animal->ageOneMonth();

        bool died = false;
        string cause = "";

        // Determine minimum age before an animal can die (after first gestation cycle)
        int minDeathAge = 12; // Mammals can only die after 12 months
        if (animal->getCategory() == "Fish") {
            minDeathAge = 6;  // Fish can only die after 6 months
        }
        else if (animal->getCategory() == "Bird") {
            minDeathAge = 9;  // Birds can only die after 9 months
        }

        // Only check death conditions after the animal has passed its first breeding age
        if (animal->getAge() > minDeathAge) {
            // Check natural death by species age limit
            if (animal->isTooOld()) {
                died = true;
                cause = "old age (reached " + to_string(animal->getMaxLifespan()) + " months)";
            }
            // Otherwise check small random monthly chance (4%) of illness or accident
            else if ((rand() % 100) < MONTHLY_HAZARD_CHANCE) {
                died = true;
                cause = getRandomDeathCause();
            }
        }

        if (died) {
            cout << "[DEATH]A " << animal->getGender() << " " << animal->getSpecies()
                << " (" << animal->getAge() << " months old) died due to " << cause << ".\n";
            delete animal;
            deathCount++;
        }
        else {
            survivors.push_back(animal);
        }
    }
    animals = survivors;

    // 2. Reproduction phase
    vector<Animal*> newborns;
    int birthCount = 0;
    bool capacityWarningShown = false;

    for (Animal* animal : animals) {
        if (animal->canGiveBirth()) {
            // Check if there is at least one surviving male of the same species
            if (hasMaleOfSpecies(animal->getSpecies())) {
                if (static_cast<int>(animals.size() + newborns.size()) < MAX_CAPACITY) {
                    Animal* baby = animal->createOffspring();
                    newborns.push_back(baby);
                    birthCount++;
                    cout << "[BIRTH] A " << baby->getGender() << " " << baby->getSpecies()
                        << " was born!\n";
                }
                else if (!capacityWarningShown) {
                    cout << "[CAPACITY FULL] The ark has reached its maximum limit of "
                        << MAX_CAPACITY << " animals! No more births allowed.\n";
                    capacityWarningShown = true;
                }
            }
        }
    }

    // Add newborns to the ark population
    for (Animal* baby : newborns) {
        animals.push_back(baby);
    }

    if (deathCount == 0 && birthCount == 0) {
        cout << "No births or deaths this month.\n";
    }

    // 3. Evaluate Win / Game Over conditions
    evaluateGameStatus();
}

void Ark::evaluateGameStatus() {
    const string requiredSpecies[6] = { "cat", "dog", "eagle", "parakeet", "goldfish", "shark" };

    for (const string& sp : requiredSpecies) {
        int males = 0;
        int females = 0;

        for (const Animal* animal : animals) {
            if (animal->getSpecies() == sp) {
                if (animal->getGender() == "male") males++;
                else females++;
            }
        }

        // Immediate Game Over if any species becomes extinct
        if (males + females == 0) {
            gameOver = true;
            endReason = "EXTINCTION! All " + sp + "s have died. Game Over!";
            return;
        }

        // Immediate Game Over if any species can no longer reproduce
        if (males == 0 || females == 0) {
            gameOver = true;
            string missingGender = (males == 0) ? "males" : "females";
            endReason = "REPRODUCTION IMPOSSIBLE! No " + missingGender + " left for species: " + sp + ". Game Over!";
            return;
        }
    }

    // Check Victory condition at month 36
    if (currentMonth >= TARGET_MONTH) {
        gameWon = true;
        endReason = "CONGRATULATIONS! You survived all " + to_string(TARGET_MONTH)
            + " months withh every species intact and able to reproduce!";
    }
}

void Ark::displayInventory() const {
    cout << "\n--- ARK INVENTORY ---\n";
    for (size_t i = 0; i < animals.size(); i++) {
        cout << "Animal #" << (i + 1) << ": " << animals[i]->getDescription() << "\n";
    }
    displayStatisticalSummary();
}

void Ark::displayStatisticalSummary() const {
    const string speciesList[6] = { "cat", "dog", "eagle", "parakeet", "goldfish", "shark" };

    cout << "\nSTATISTICAL SUMMARY\n";
    cout << "Total Population : " << animals.size() << " / " << MAX_CAPACITY
        << " (" << (MAX_CAPACITY - animals.size()) << " spots remaining)\n";
    cout << "Journey Progress : Month " << currentMonth << " / " << TARGET_MONTH << "\n\n";

    cout << left << setw(12) << "Species"
        << setw(8) << "Total"
        << setw(8) << "Males"
        << setw(10) << "Females"
        << "Status\n";
    cout << "------------------------------\n";

    for (const string& sp : speciesList) {
        int males = 0;
        int females = 0;
        for (const Animal* a : animals) {
            if (a->getSpecies() == sp) {
                if (a->getGender() == "male") males++;
                else females++;
            }
        }
        int total = males + females;
        string status = "Healthy";
        if (males == 1 || females == 1) {
            status = "At risk of extinction";
        }

        cout << left << setw(12) << sp
            << setw(8) << total
            << setw(8) << males
            << setw(10) << females
            << status << "\n";
    }
    cout << "-------\n\n";
}

bool Ark::saveGame(const string& filename) const {
    ofstream outFile(filename);
    if (!outFile.is_open()) {
        return false;
    }

    outFile << currentMonth << "\n";
    outFile << animals.size() << "\n";

    for (const Animal* animal : animals) {
        outFile << animal->getSpecies() << " "
            << animal->getGender() << " "
            << animal->getAge() << "\n";
    }

    outFile.close();
    return true;
}

bool Ark::loadGame(const string& filename) {
    ifstream inFile(filename);
    if (!inFile.is_open()) {
        return false;
    }

    int loadedMonth = 0;
    size_t count = 0;

    if (!(inFile >> loadedMonth >> count)) {
        inFile.close();
        return false;
    }

    vector<Animal*> loadedAnimals;
    for (size_t i = 0; i < count; i++) {
        string species, gender;
        int age;
        if (!(inFile >> species >> gender >> age)) {
            for (Animal* a : loadedAnimals) delete a;
            inFile.close();
            return false;
        }
        Animal* animal = createAnimalBySpecies(species, gender, age);
        if (animal != nullptr) {
            loadedAnimals.push_back(animal);
        }
    }

    inFile.close();

    clearAnimals();
    animals = loadedAnimals;
    currentMonth = loadedMonth;
    gameOver = false;
    gameWon = false;
    endReason = "";

    evaluateGameStatus();
    return true;
}

int Ark::getCurrentMonth() const { return currentMonth; }
bool Ark::isGameOver() const { return gameOver; }
bool Ark::isGameWon() const {return gameWon; }
string Ark::getEndReason() const { return endReason;}
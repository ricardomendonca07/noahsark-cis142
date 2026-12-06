#ifndef ANIMAL_H
#define ANIMAL_H

#include <string>
#include <cstdlib>

using namespace std;

// Base class representing a generic animal on Noah's Ark
class Animal {
protected:
    string species;
    string category; // "Mammal", "Bird", or "Fish"
    string gender;   // "male" or "female"
    int age;         // Age in months
    int maxLifespan; // Maximum age in months before dying of old age

public:
    Animal(string species, string category, string gender, int age, int maxLifespan);
    virtual ~Animal() {}

    // Getters
    string getSpecies() const;
    string getCategory() const;
    string getGender() const;
    int getAge() const;
    int getMaxLifespan() const;

    // Increases animal's age by 1 month
    void ageOneMonth();

    // Checks if the animal has reached its species' maximum lifespan
    bool isTooOld() const;

    // Returns formatted description required by inventory output
    string getDescription() const;

    // Pure virtual methods implemented by derived classes
    virtual bool canGiveBirth() const = 0;
    virtual Animal* createOffspring() const = 0;

    // Helper to randomly assign "male" or "female" to a newborn
    static string getRandomGender();
};

// Intermediate Classes (Category Inheritance)

class Mammal : public Animal {
public:
    Mammal(string species, string gender, int age, int maxLifespan);
    // Female mammals give birth once every 12 months
    bool canGiveBirth() const override;
};

class Bird : public Animal {
public:
    Bird(string species, string gender, int age, int maxLifespan);
    // Female birds give birth once every 9 months
    bool canGiveBirth() const override;
};

class Fish : public Animal {
public:
    Fish(string species, string gender, int age, int maxLifespan);
    // Female fish give birth once every 6 months
    bool canGiveBirth() const override;
};

// Species Classes

class Cat : public Mammal {
public:
    Cat(string gender, int age = 0);
    Animal* createOffspring() const override;
};

class Dog : public Mammal {
public:
    Dog(string gender, int age = 0);
    Animal* createOffspring() const override;
};

class Eagle : public Bird {
public:
    Eagle(string gender, int age = 0);
    Animal* createOffspring() const override;
};

class Parakeet : public Bird {
public:
    Parakeet(string gender, int age = 0);
    Animal* createOffspring() const override;
};

class Goldfish : public Fish {
public:
    Goldfish(string gender, int age = 0);
    Animal* createOffspring() const override;
};

class Shark : public Fish {
public:
    Shark(string gender, int age = 0);
    Animal* createOffspring() const override;
};

#endif

#include "Animal.h"

// Base Animal constructor
Animal::Animal(string species, string category, string gender, int age, int maxLifespan)
    : species(species), category(category), gender(gender), age(age), maxLifespan(maxLifespan) {
}

string Animal::getSpecies() const { return species; }
string Animal::getCategory() const { return category; }
string Animal::getGender() const { return gender; }
int Animal::getAge() const { return age; }
int Animal::getMaxLifespan() const { return maxLifespan; }

void Animal::ageOneMonth() {
    age++;
}

bool Animal::isTooOld() const {
    return age >= maxLifespan;
}

string Animal::getDescription() const {
    return "I am a " + gender + " " + species + ", " + to_string(age) + " months old";
}

string Animal::getRandomGender() {
    return (rand() % 2 == 0) ? "male" : "female";
}

// Intermediate Classes Implementation

Mammal::Mammal(string species, string gender, int age, int maxLifespan)
    : Animal(species, "Mammal", gender, age, maxLifespan) {
}

bool Mammal::canGiveBirth() const {
    return (gender == "female" && age > 0 && age % 12 == 0);
}

Bird::Bird(string species, string gender, int age, int maxLifespan)
    : Animal(species, "Bird", gender, age, maxLifespan) {
}

bool Bird::canGiveBirth() const {
    return (gender == "female" && age > 0 && age % 9 == 0);
}

Fish::Fish(string species, string gender, int age, int maxLifespan)
    : Animal(species, "Fish", gender, age, maxLifespan) {
}

bool Fish::canGiveBirth() const {
    return (gender == "female" && age > 0 && age % 6 == 0);
}


// Species Implementation

Cat::Cat(string gender, int age) : Mammal("cat", gender, age, 30) {}
Animal* Cat::createOffspring() const {
    return new Cat(getRandomGender(), 0);
}

Dog::Dog(string gender, int age) : Mammal("dog", gender, age, 32) {}
Animal* Dog::createOffspring() const {
    return new Dog(getRandomGender(), 0);
}

Eagle::Eagle(string gender, int age) : Bird("eagle", gender, age, 34) {}
Animal* Eagle::createOffspring() const {
    return new Eagle(getRandomGender(), 0);
}

Parakeet::Parakeet(string gender, int age) : Bird("parakeet", gender, age, 27) {}
Animal* Parakeet::createOffspring() const {
    return new Parakeet(getRandomGender(), 0);
}

Goldfish::Goldfish(string gender, int age) : Fish("goldfish", gender, age, 24) {}
Animal* Goldfish::createOffspring() const {
    return new Goldfish(getRandomGender(), 0);
}

Shark::Shark(string gender, int age) : Fish("shark", gender, age, 35) {}
Animal* Shark::createOffspring() const {
    return new Shark(getRandomGender(), 0);
}
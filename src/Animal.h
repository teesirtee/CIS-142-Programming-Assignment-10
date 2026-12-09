// CIS142 Introduction to C++ Fall 2026
// Program #10: The Noah's Ark Inventory Application (10B Update)
// Author: Tee Soe
// Date Due: 12/11/2026
//
// Animal.h - Animal base class, the Mammal/Bird/Fish groups and the six species.

#ifndef ANIMAL_H
#define ANIMAL_H

#include <memory>
#include <string>

enum class Gender { Male, Female };

// Every species aboard, in inventory order.
const int SPECIES_COUNT = 6;
const char* const SPECIES[SPECIES_COUNT] = {"cat", "dog", "goldfish", "shark", "eagle", "parakeet"};

std::string monthsText(int months);   // "1 month", "12 months"

class Animal {
public:
    Animal(Gender g, int ageInMonths) : gender(g), age(ageInMonths) {}
    virtual ~Animal() = default;

    // Creates an animal of the named species; nullptr if the name is unknown.
    static std::unique_ptr<Animal> create(const std::string& species, Gender g, int ageInMonths = 0);

    virtual std::string getSpecies() const = 0;
    virtual int getBirthInterval() const = 0;      // months between births
    virtual int getFoodNeed() const = 0;           // food eaten per month
    virtual bool canBeReleased() const = 0;        // only fish and birds survive the flood
    virtual double getAccidentRisk() const = 0;    // monthly chance of a fatal accident

    void ageOneMonth() { ++age; }
    bool isInHeat() const { return gender == Gender::Female && age > 0 && age % getBirthInterval() == 0; }
    std::string name() const;       // "female cat"
    std::string describe() const;   // "I am a female cat, 12 months old"

    Gender getGender() const { return gender; }
    int getAge() const { return age; }
    bool isSick() const { return sick; }
    void setSick(bool value) { sick = value; }

private:
    Gender gender;
    int age;
    bool sick = false;
};

// Groups: birth interval, release rule and accident risk.
// Every class inherits the (gender, age) constructor.
class Mammal : public Animal {
public:
    using Animal::Animal;
    int getBirthInterval() const override { return 12; }
    bool canBeReleased() const override { return false; }
    double getAccidentRisk() const override { return 0.0005; }
};

class Bird : public Animal {
public:
    using Animal::Animal;
    int getBirthInterval() const override { return 9; }
    bool canBeReleased() const override { return true; }
    double getAccidentRisk() const override { return 0.001; }
};

class Fish : public Animal {
public:
    using Animal::Animal;
    int getBirthInterval() const override { return 6; }
    bool canBeReleased() const override { return true; }
    double getAccidentRisk() const override { return 0.0015; }
};

// Species: name and food need.
class Cat : public Mammal {
public:
    using Mammal::Mammal;
    std::string getSpecies() const override { return "cat"; }
    int getFoodNeed() const override { return 4; }
};

class Dog : public Mammal {
public:
    using Mammal::Mammal;
    std::string getSpecies() const override { return "dog"; }
    int getFoodNeed() const override { return 6; }
};

class Goldfish : public Fish {
public:
    using Fish::Fish;
    std::string getSpecies() const override { return "goldfish"; }
    int getFoodNeed() const override { return 2; }
};

class Shark : public Fish {
public:
    using Fish::Fish;
    std::string getSpecies() const override { return "shark"; }
    int getFoodNeed() const override { return 6; }
};

class Eagle : public Bird {
public:
    using Bird::Bird;
    std::string getSpecies() const override { return "eagle"; }
    int getFoodNeed() const override { return 4; }
};

class Parakeet : public Bird {
public:
    using Bird::Bird;
    std::string getSpecies() const override { return "parakeet"; }
    int getFoodNeed() const override { return 2; }
};

#endif

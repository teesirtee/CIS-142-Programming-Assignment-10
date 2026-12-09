// CIS142 Introduction to C++ Fall 2026
// Program #10: The Noah's Ark Inventory Application (10B Update)
// Author: Tee Soe
// Date Due: 12/11/2026
//
// Animal.cpp - Animal factory and text descriptions.

#include "Animal.h"

std::string monthsText(int months)
{
    return std::to_string(months) + (months == 1 ? " month" : " months");
}

std::unique_ptr<Animal> Animal::create(const std::string& species, Gender g, int ageInMonths)
{
    Animal* animal = nullptr;
    if (species == "cat")
        animal = new Cat(g, ageInMonths);
    else if (species == "dog")
        animal = new Dog(g, ageInMonths);
    else if (species == "goldfish")
        animal = new Goldfish(g, ageInMonths);
    else if (species == "shark")
        animal = new Shark(g, ageInMonths);
    else if (species == "eagle")
        animal = new Eagle(g, ageInMonths);
    else if (species == "parakeet")
        animal = new Parakeet(g, ageInMonths);
    return std::unique_ptr<Animal>(animal);
}

std::string Animal::name() const
{
    return (gender == Gender::Female ? "female " : "male ") + getSpecies();
}

std::string Animal::describe() const
{
    return "I am a " + name() + ", " + monthsText(age) + " old";
}

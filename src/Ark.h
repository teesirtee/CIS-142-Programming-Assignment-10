// CIS142 Introduction to C++ Fall 2026
// Program #10: The Noah's Ark Inventory Application (10B Update)
// Author: Tee Soe
// Date Due: 12/11/2026
//
// Ark.h - The animals aboard, the supplies and the rules of the voyage (no console I/O).

#ifndef ARK_H
#define ARK_H

#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

#include "Animal.h"

const int ARK_CAPACITY = 50;    // no birth may push the population above this
const int VOYAGE_MONTHS = 36;   // reach this month with every species able to breed to win

enum class Difficulty { Easy, Normal, Hard };

class Ark {
public:
    explicit Ark(Difficulty level = Difficulty::Normal);   // one female and one male of each species, age 0

    std::vector<std::string> passMonth();          // simulates one month; returns what happened
    std::string treat(int index);                  // cures a sick animal with one dose of medicine
    std::string release(int index);                // sets a fish or bird free
    bool canRelease(const Animal& animal) const;   // a fish or bird that is not the last of its gender
    void toggleRations() { halfRations = !halfRations; }

    std::string lossReason() const;                // why the voyage is lost; "" while every species can breed
    bool isOver() const { return month >= VOYAGE_MONTHS || !lossReason().empty(); }
    bool isWon() const { return month >= VOYAGE_MONTHS && lossReason().empty(); }
    int count(const std::string& species, Gender g) const;
    int foodNeeded() const;                        // food eaten per month at the current rations
    int score() const;

    bool save(std::ostream& out) const;
    bool load(std::istream& in);                   // replaces this voyage; false (ark unchanged) if invalid

    const std::vector<std::unique_ptr<Animal>>& getAnimals() const { return animals; }
    int population() const { return static_cast<int>(animals.size()); }
    int getMonth() const { return month; }
    int getFood() const { return food; }
    int getMedicine() const { return medicine; }
    bool onHalfRations() const { return halfRations; }
    int getBorn() const { return born; }
    int getDied() const { return died; }
    int getReleased() const { return released; }

private:
    // The steps of passMonth(), in order.
    void applyEvent(std::vector<std::string>& report, int& gathered, double& illness);
    double feed(std::vector<std::string>& report, int gathered);
    void updateHealth(std::vector<std::string>& report, double illness, double starvation);
    void giveBirth(std::vector<std::string>& report);

    std::vector<std::unique_ptr<Animal>> animals;   // grouped by species, oldest first
    Difficulty difficulty;
    int month = 0;
    int food;
    int medicine;
    bool halfRations = false;
    int born = 0;
    int died = 0;
    int released = 0;
};

#endif

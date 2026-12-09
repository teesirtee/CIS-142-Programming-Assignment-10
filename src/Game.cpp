// CIS142 Introduction to C++ Fall 2026
// Program #10: The Noah's Ark Inventory Application (10B Update)
// Author: Tee Soe
// Date Due: 12/11/2026
//
// Game.cpp - Menus, validated input and every message the player sees.

#include "Game.h"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <utility>

namespace {

const char* const SAVE_FILE = "noahs_ark_save.txt";

// Reads one line; ends the program if input has closed.
std::string readLine(const std::string& prompt)
{
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        std::cout << "\nInput closed. Goodbye!\n";
        std::exit(0);
    }
    return line;
}

// Asks until the player enters one whole number from low to high.
int readNumber(const std::string& prompt, int low, int high)
{
    while (true) {
        std::istringstream in(readLine(prompt));
        int number = 0;
        char extra = 0;
        if (in >> number && !(in >> extra) && number >= low && number <= high)
            return number;
        std::cout << "Please enter a number from " << low << " to " << high << ".\n";
    }
}

// Asks until the player answers y or n.
bool readYesNo(const std::string& prompt)
{
    while (true) {
        std::istringstream in(readLine(prompt));
        std::string answer;
        in >> answer;
        if (answer == "y" || answer == "Y")
            return true;
        if (answer == "n" || answer == "N")
            return false;
        std::cout << "Please enter y or n.\n";
    }
}

// Prints the animals that match in inventory format, numbered by inventory position; returns how many.
template <typename Match>
int listAnimals(const Ark& ark, Match match)
{
    const auto& animals = ark.getAnimals();
    int shown = 0;
    for (std::size_t i = 0; i < animals.size(); ++i)
        if (match(*animals[i])) {
            std::cout << "Animal #" << i + 1 << ": " << animals[i]->describe() << '\n';
            ++shown;
        }
    return shown;
}

}  // namespace

// Plays voyages until the player quits or declines another.
void Game::run()
{
    std::cout << "=== The Noah's Ark Inventory Application ===\n"
              << "Keep every species able to breed for " << VOYAGE_MONTHS << " months. The ark holds at most "
              << ARK_CAPACITY << " animals.\n";
    do {
        startVoyage();
    } while (playVoyage() && readYesNo("\nStart another voyage? (y/n): "));
}

// Offers the saved voyage first; otherwise asks for a difficulty and starts fresh.
void Game::startVoyage()
{
    std::ifstream file(SAVE_FILE);
    if (file) {
        Ark saved;
        if (!saved.load(file))
            std::cout << SAVE_FILE << " is damaged and cannot be loaded.\n";
        else if (readYesNo("Continue your saved voyage (month " + std::to_string(saved.getMonth()) + ")? (y/n): ")) {
            ark = std::move(saved);
            return;
        }
    }
    std::cout << "\nChoose a difficulty:\n"
              << "1 - Easy (more food and medicine, less illness)\n"
              << "2 - Normal\n"
              << "3 - Hard (less food and medicine, more illness)\n";
    ark = Ark(static_cast<Difficulty>(readNumber("Enter your choice: ", 1, 3) - 1));
    std::cout << "One female and one male of every species walk aboard.\n";
}

// Menu loop; ends when the voyage is won or lost, or the player quits.
bool Game::playVoyage()
{
    while (!ark.isOver()) {
        showMenu();
        switch (readNumber("Enter your choice: ", 1, 7)) {
        case 1:   // let a month pass and print its report
            std::cout << "\n--- Month " << ark.getMonth() + 1 << " ---\n";
            for (const std::string& line : ark.passMonth())
                std::cout << line << '\n';
            break;
        case 2:   // check inventory
            showInventory();
            break;
        case 3:   // quit, offering to save first
            if (readYesNo("Save before quitting? (y/n): "))
                saveVoyage();
            return false;
        case 4:   // treat a sick animal
            treatAnimal();
            break;
        case 5:   // release a fish or bird
            releaseAnimal();
            break;
        case 6:   // switch between full and half rations
            ark.toggleRations();
            std::cout << "The animals are now on " << (ark.onHalfRations() ? "half" : "full") << " rations.\n";
            break;
        case 7:   // save
            saveVoyage();
            break;
        }
    }
    showResult();
    return true;
}

// Status line, then the assignment's menu (1-3) and the added options (4-7).
void Game::showMenu() const
{
    int sick = 0;
    for (const auto& animal : ark.getAnimals())
        if (animal->isSick())
            ++sick;
    std::cout << "\nAnimals: " << ark.population() << '/' << ARK_CAPACITY << ", " << sick << " sick | Food: "
              << ark.getFood() << ", " << ark.foodNeeded() << " eaten a month on "
              << (ark.onHalfRations() ? "half" : "full") << " rations | Medicine: " << ark.getMedicine() << '\n'
              << "You have been on the ark for " << monthsText(ark.getMonth()) << ". Would you like to:\n"
              << "1 - Let another month pass\n"
              << "2 - Check inventory\n"
              << "3 - Quit\n"
              << "4 - Treat a sick animal\n"
              << "5 - Release a fish or bird\n"
              << "6 - Switch to " << (ark.onHalfRations() ? "full" : "half") << " rations\n"
              << "7 - Save voyage\n";
}

// Every animal in the assignment's format, then a female/male count per species.
void Game::showInventory() const
{
    listAnimals(ark, [](const Animal&) { return true; });
    std::cout << ark.population() << " animals aboard. Females/males:";
    for (int i = 0; i < SPECIES_COUNT; ++i)
        std::cout << (i > 0 ? ", " : " ") << SPECIES[i] << ' ' << ark.count(SPECIES[i], Gender::Female) << '/'
                  << ark.count(SPECIES[i], Gender::Male);
    std::cout << '\n';
}

// Lists sick animals and cures the one chosen, if medicine is left.
void Game::treatAnimal()
{
    if (listAnimals(ark, [](const Animal& animal) { return animal.isSick(); }) == 0)
        std::cout << "No animal is sick.\n";
    else if (ark.getMedicine() == 0)
        std::cout << "There is no medicine left.\n";
    else {
        std::cout << "Medicine left: " << ark.getMedicine() << '\n';
        int number = readNumber("Animal # to treat (0 to cancel): ", 0, ark.population());
        if (number > 0)
            std::cout << ark.treat(number - 1) << '\n';
    }
}

// Lists the fish and birds that may leave and releases the one chosen.
void Game::releaseAnimal()
{
    if (listAnimals(ark, [this](const Animal& animal) { return ark.canRelease(animal); }) == 0) {
        std::cout << "No animal can be released: only fish and birds, and never the last of a gender.\n";
        return;
    }
    int number = readNumber("Animal # to release (0 to cancel): ", 0, ark.population());
    if (number > 0)
        std::cout << ark.release(number - 1) << '\n';
}

// Writes the voyage to SAVE_FILE in the folder the program runs from.
void Game::saveVoyage() const
{
    std::ofstream file(SAVE_FILE);
    std::cout << (ark.save(file) ? "Voyage saved to " : "Could not save to ") << SAVE_FILE << ".\n";
}

// Final inventory, win or loss message and voyage totals.
void Game::showResult() const
{
    std::cout << "\nFinal inventory:\n";
    showInventory();
    if (ark.isWon())
        std::cout << "The waters have receded after " << VOYAGE_MONTHS << " months. Every species survived. You win!\n";
    else
        std::cout << "Game over after " << monthsText(ark.getMonth()) << ". " << ark.lossReason() << '\n';
    std::cout << "Born: " << ark.getBorn() << " | Died: " << ark.getDied() << " | Released: " << ark.getReleased()
              << " | Score: " << ark.score() << '\n';
}

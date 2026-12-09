// CIS142 Introduction to C++ Fall 2026
// Program #10: The Noah's Ark Inventory Application (10B Update)
// Author: Tee Soe
// Date Due: 12/11/2026
//
// Ark.cpp - Monthly simulation, player actions, win/loss rules and the save format.

#include "Ark.h"

#include <algorithm>
#include <ctime>
#include <istream>
#include <ostream>
#include <random>
#include <utility>

namespace {

// Settings that change with the difficulty level.
struct Level {
    int food, medicine;         // starting supplies
    int gatherMin, gatherMax;   // food the crew gathers each month
    double illness;             // monthly chance a healthy animal falls ill
};
const Level LEVELS[] = {
    {750, 8, 85, 125, 0.002},   // Easy
    {550, 5, 65, 105, 0.005},   // Normal
    {400, 4, 50, 85, 0.013},    // Hard
};

const double EVENT_CHANCE = 0.35;          // monthly chance of a random event
const double STORM_ILLNESS = 0.05;         // extra illness chance during a storm
const double HALF_RATION_ILLNESS = 0.02;   // extra illness chance on half rations
const int CROWDED = 30;                    // above this population illness spreads faster
const double CROWDING_ILLNESS = 0.002;     // extra illness chance per animal above CROWDED
const double SICK_DEATH = 0.15;            // monthly chance an untreated sick animal dies
const double RECOVERY = 0.35;              // otherwise, chance it recovers on its own
const double STARVATION = 0.5;             // chance to starve in a month with no food at all
const char* const SAVE_TAG = "NOAHS_ARK_SAVE";
const int SAVE_VERSION = 1;

const Level& levelOf(Difficulty difficulty)
{
    return LEVELS[static_cast<int>(difficulty)];
}

std::mt19937& rng()
{
    static std::mt19937 engine(std::random_device{}() ^ static_cast<unsigned>(std::time(nullptr)));
    return engine;
}

bool chance(double probability)
{
    return std::uniform_real_distribution<double>(0.0, 1.0)(rng()) < probability;
}

int between(int low, int high)
{
    return std::uniform_int_distribution<int>(low, high)(rng());
}

// Position in SPECIES, which sets the inventory order.
int speciesIndex(const std::string& species)
{
    int i = 0;
    while (i < SPECIES_COUNT && species != SPECIES[i])
        ++i;
    return i;
}

bool bySpecies(const std::unique_ptr<Animal>& a, const std::unique_ptr<Animal>& b)
{
    return speciesIndex(a->getSpecies()) < speciesIndex(b->getSpecies());
}

std::string plural(const std::string& species)
{
    return species == "goldfish" ? species : species + "s";
}

// Adds "label: a, b, c." to the report unless the list is empty.
void addList(std::vector<std::string>& report, const std::string& label, const std::vector<std::string>& names)
{
    if (names.empty())
        return;
    std::string line = label + ": " + names[0];
    for (std::size_t i = 1; i < names.size(); ++i)
        line += ", " + names[i];
    report.push_back(line + ".");
}

}  // namespace

Ark::Ark(Difficulty level)
    : difficulty(level), food(levelOf(level).food), medicine(levelOf(level).medicine)
{
    for (const char* species : SPECIES) {
        animals.push_back(Animal::create(species, Gender::Female));
        animals.push_back(Animal::create(species, Gender::Male));
    }
}

std::vector<std::string> Ark::passMonth()
{
    std::vector<std::string> report;
    ++month;
    for (auto& animal : animals)
        animal->ageOneMonth();

    const Level& level = levelOf(difficulty);
    int gathered = between(level.gatherMin, level.gatherMax);
    double illness = level.illness + (halfRations ? HALF_RATION_ILLNESS : 0.0)
                     + CROWDING_ILLNESS * std::max(0, population() - CROWDED);
    if (chance(EVENT_CHANCE))
        applyEvent(report, gathered, illness);

    double starvation = feed(report, gathered);
    updateHealth(report, illness, starvation);
    if (lossReason().empty())
        giveBirth(report);   // a lost voyage ends before any birth
    return report;
}

// One of four events: storm, calm seas, spoiled food or healing herbs.
void Ark::applyEvent(std::vector<std::string>& report, int& gathered, double& illness)
{
    switch (between(1, 4)) {
    case 1:
        gathered /= 2;
        illness += STORM_ILLNESS;
        report.push_back("Storm! The crew gathered half the usual food and illness spread.");
        break;
    case 2: {
        int extra = between(20, 50);
        food += extra;
        report.push_back("Calm seas: the crew caught " + std::to_string(extra) + " extra food.");
        break;
    }
    case 3: {
        int spoiled = food * between(10, 20) / 100;
        food -= spoiled;
        report.push_back("Rain spoiled " + std::to_string(spoiled) + " food.");
        break;
    }
    default:
        ++medicine;
        report.push_back("Healing herbs found: +1 medicine.");
        break;
    }
}

// Adds the crew's catch and feeds the animals.
// Returns each animal's chance to starve: STARVATION scaled by the share of the need left unmet.
double Ark::feed(std::vector<std::string>& report, int gathered)
{
    int need = foodNeeded();
    food += gathered;
    int eaten = std::min(food, need);
    food -= eaten;
    report.push_back("Food: " + std::to_string(gathered) + " gathered, " + std::to_string(eaten) + " eaten, "
                     + std::to_string(food) + " left.");
    if (eaten == need)
        return 0.0;
    report.push_back("Not enough food: the animals went hungry.");
    return STARVATION * (need - eaten) / need;
}

// Deaths, recoveries and new illnesses. Each risk is an independent Bernoulli trial per animal,
// so a month's deaths from one cause follow a binomial distribution: expected n * p.
// An animal that falls ill cannot die of it until the next month, so it can be treated first.
void Ark::updateHealth(std::vector<std::string>& report, double illness, double starvation)
{
    std::vector<std::unique_ptr<Animal>> survivors;
    std::vector<std::string> deaths, fellIll, recovered;
    for (auto& animal : animals) {
        bool sick = animal->isSick();
        if (chance(starvation))
            deaths.push_back(animal->name() + " (starvation)");
        else if (chance(animal->getAccidentRisk()))
            deaths.push_back(animal->name() + " (accident)");
        else if (sick && chance(SICK_DEATH))
            deaths.push_back(animal->name() + " (illness)");
        else {
            if (sick && chance(RECOVERY)) {
                animal->setSick(false);
                recovered.push_back(animal->name());
            }
            else if (!sick && chance(illness)) {
                animal->setSick(true);
                fellIll.push_back(animal->name());
            }
            survivors.push_back(std::move(animal));
        }
    }
    animals.swap(survivors);
    died += static_cast<int>(deaths.size());

    addList(report, "Died", deaths);
    addList(report, "Fell ill", fellIll);
    addList(report, "Recovered", recovered);
}

// Every female in heat has one baby of her species while there is room.
// Mothers go in random order so every species has the same chance at the last places.
void Ark::giveBirth(std::vector<std::string>& report)
{
    std::vector<const Animal*> mothers;
    for (const auto& animal : animals)
        if (animal->isInHeat())
            mothers.push_back(animal.get());
    std::shuffle(mothers.begin(), mothers.end(), rng());

    std::vector<std::string> babies;
    for (const Animal* mother : mothers) {
        if (population() >= ARK_CAPACITY)
            break;
        animals.push_back(Animal::create(mother->getSpecies(), chance(0.5) ? Gender::Female : Gender::Male));
        babies.push_back(animals.back()->name());
    }
    born += static_cast<int>(babies.size());
    std::stable_sort(animals.begin(), animals.end(), bySpecies);   // newborns go last in their species

    addList(report, "Born", babies);
    if (mothers.size() > babies.size())
        report.push_back("The ark is full: " + std::to_string(mothers.size() - babies.size())
                         + " more could not be born.");
}

std::string Ark::treat(int index)
{
    if (index < 0 || index >= population())
        return "There is no such animal.";
    Animal& animal = *animals[static_cast<std::size_t>(index)];
    if (!animal.isSick())
        return "The " + animal.name() + " is not sick.";
    if (medicine == 0)
        return "There is no medicine left.";
    --medicine;
    animal.setSick(false);
    return "The " + animal.name() + " is cured.";
}

std::string Ark::release(int index)
{
    if (index < 0 || index >= population())
        return "There is no such animal.";
    auto animal = animals.begin() + index;
    std::string name = (*animal)->name();
    if (!canRelease(**animal))
        return "The " + name + " must stay aboard.";
    animals.erase(animal);
    ++released;
    return "The " + name + " was released into the flood.";
}

bool Ark::canRelease(const Animal& animal) const
{
    return animal.canBeReleased() && count(animal.getSpecies(), animal.getGender()) > 1;
}

std::string Ark::lossReason() const
{
    for (const char* species : SPECIES) {
        int males = count(species, Gender::Male);
        int females = count(species, Gender::Female);
        if (males + females == 0)
            return "The " + plural(species) + " are extinct.";
        if (males == 0 || females == 0)
            return "The " + plural(species) + " cannot reproduce: no " + (males == 0 ? "male" : "female")
                   + " is left.";
    }
    return "";
}

int Ark::count(const std::string& species, Gender g) const
{
    int total = 0;
    for (const auto& animal : animals)
        if (animal->getGender() == g && animal->getSpecies() == species)
            ++total;
    return total;
}

int Ark::foodNeeded() const
{
    int total = 0;
    for (const auto& animal : animals)
        total += animal->getFoodNeed();
    return halfRations ? (total + 1) / 2 : total;
}

// 20 per month, 10 per animal aboard, -15 per death, +500 for a win; x2 on Normal, x3 on Hard.
int Ark::score() const
{
    int points = month * 20 + population() * 10 - died * 15 + (isWon() ? 500 : 0);
    return std::max(points, 0) * (static_cast<int>(difficulty) + 1);
}

// Format: "NOAHS_ARK_SAVE 1"; difficulty month food medicine halfRations born died released;
// the number of animals; one "gender species age sick" line per animal.
bool Ark::save(std::ostream& out) const
{
    out << SAVE_TAG << ' ' << SAVE_VERSION << '\n'
        << static_cast<int>(difficulty) << ' ' << month << ' ' << food << ' ' << medicine << ' ' << halfRations
        << ' ' << born << ' ' << died << ' ' << released << '\n'
        << animals.size() << '\n';
    for (const auto& animal : animals)
        out << animal->name() << ' ' << animal->getAge() << ' ' << animal->isSick() << '\n';
    return static_cast<bool>(out.flush());
}

bool Ark::load(std::istream& in)
{
    Ark loaded;
    std::string tag;
    int version = 0, level = 0, size = 0;
    in >> tag >> version >> level >> loaded.month >> loaded.food >> loaded.medicine >> loaded.halfRations
        >> loaded.born >> loaded.died >> loaded.released >> size;
    if (!in || tag != SAVE_TAG || version != SAVE_VERSION || level < 0 || level > 2
        || loaded.month > VOYAGE_MONTHS || size > ARK_CAPACITY
        || std::min({loaded.month, loaded.food, loaded.medicine, loaded.born, loaded.died, loaded.released, size}) < 0)
        return false;
    loaded.difficulty = static_cast<Difficulty>(level);

    loaded.animals.clear();
    for (int i = 0; i < size; ++i) {
        std::string gender, species;
        int age = -1;
        bool sick = false;
        in >> gender >> species >> age >> sick;
        auto animal = Animal::create(species, gender == "male" ? Gender::Male : Gender::Female, age);
        if (!in || !animal || (gender != "male" && gender != "female") || age < 0 || age > loaded.month)
            return false;   // also rejects age > month: every animal boarded at month 0 or was born since
        animal->setSick(sick);
        loaded.animals.push_back(std::move(animal));
    }
    std::stable_sort(loaded.animals.begin(), loaded.animals.end(), bySpecies);
    *this = std::move(loaded);
    return true;
}

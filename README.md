# The Noah's Ark Inventory Application

- **Course:** CIS142 Introduction to C++, Fall 2026, Program #10 (10B Update)
- **Author:** Tee Soe
- **Due Date:** 12/11/2026
- **Goal:** Keep at least one male and one female of all 6 species alive for 36 months without going over 50 animals.
- **Sample Output:** [SAMPLE_RUN.txt](SAMPLE_RUN.txt)

## Download and Run (Recommended)

- **Windows executable:** Download `NoahsArk-Windows.zip` from the [Latest Release](https://github.com/teesirtee/CIS-142-Programming-Assignment-10/releases/latest).
- Extract the zip and run `noahs_ark.exe` directly. No compiler or setup is necessary.

## Build from Source

- Built with standard C++11 and the standard library. No extra libraries are necessary.

| Tool | Steps |
|---|---|
| Visual Studio | Create a C++ **Empty Project**, add all 7 files from `src/` (Project > Add Existing Item), and press **Ctrl+F5**. |
| g++ / clang++ | Run `g++ -std=c++11 -O2 -o noahs_ark src/*.cpp` and then `./noahs_ark`. |
| CMake | Run `cmake -S . -B build` and `cmake --build build --config Release`, then run `noahs_ark` from `build/` (`build/Release/` in Visual Studio). |

- The save file `noahs_ark_save.txt` is written to the folder the program runs from.

## How to Play

```
You have been on the ark for 11 months. Would you like to:
1 - Let another month pass
2 - Check inventory
3 - Quit
4 - Treat a sick animal
5 - Release a fish or bird
6 - Switch to half rations
7 - Save voyage
```

- Options 1-3 match the original assignment menu.
- The status line above the menu shows total animals, sick animals, food left, food used per month, and medicine left.

| Group | Species | Gives birth every | Food per month | Monthly accident risk | Can be released |
|---|---|---|---|---|---|
| Mammal | cat, dog | 12 months | 4, 6 | 0.05% | No (would drown) |
| Fish | goldfish, shark | 6 months | 2, 6 | 0.15% | Yes |
| Bird | eagle, parakeet | 9 months | 4, 2 | 0.1% | Yes |

### Order of Events Each Month

1. Every animal ages by 1 month.
2. There is a 35% chance of a random event like a storm, calm seas, rain that spoils food, or healing herbs.
3. The crew gathers food and the animals eat. Running out of food can cause animals to starve.
4. Health updates happen for accidents, sick animals dying (15%) or recovering (35%), and healthy animals getting sick.
5. Each female in heat gives birth to 1 baby if every species can still breed and there is room under 50.

- **Win:** Reach month 36 with at least one male and one female of every species.
- **Lose:** The game ends right away if a species dies out or has no males or no females left.

| Setting | Easy | Normal | Hard |
|---|---|---|---|
| Starting food | 750 | 550 | 400 |
| Food gathered per month | 85-125 | 65-105 | 50-85 |
| Starting medicine | 8 | 5 | 4 |
| Base monthly illness chance | 0.2% | 0.5% | 1.3% |
| Score multiplier | x1 | x2 | x3 |

## Assignment Requirements

| Requirement | Where It Is Implemented |
|---|---|
| Mammals, birds, and fish with 2 species each | `Mammal`, `Bird`, `Fish`, and the 6 species classes in `Animal.h` |
| Start with 1 male and 1 female of each species at 0 months old | `Ark::Ark()` |
| Menu options 1-3 | `Game::showMenu()` |
| Monthly aging and births for females in heat | `Ark::passMonth()`, `Animal::isInHeat()`, `Ark::giveBirth()` |
| Inventory lines like `Animal #1: I am a female cat, 12 months old` | `Game::showInventory()`, `Animal::describe()` |
| Birth intervals (mammals 12 mo, fish 6 mo, birds 9 mo) | `getBirthInterval()` in `Mammal`, `Fish`, `Bird` |
| Win at month 36 with all species able to breed | `Ark::isWon()`, `VOYAGE_MONTHS` |
| Never go over 50 animals | `ARK_CAPACITY` checked before every birth in `Ark::giveBirth()` |
| Animals can die | Accidents, illness, and starvation in `Ark::updateHealth()` |
| Game ends right away if a species is extinct or cannot reproduce | `Ark::lossReason()` checked after every action in `Game::playVoyage()` |
| Save and reload the game | Option 7, save on quit, and resume on start in `Ark::save()`, `Ark::load()`, `Game::startVoyage()` |
| Multiple files, comments, and documentation | 7 files in `src/` and this README |

## Added Features

- **Difficulty levels**
  - Easy, Normal, and Hard adjust starting food, monthly food gathered, medicine, illness rate, and the score multiplier.
- **Food and rations**
  - Each species eats a set amount every month and the crew gathers a random amount.
  - Half rations cut food use in half but add 2% to the illness chance.
  - A food shortage gives each animal a chance to starve based on how much food is missing, up to 50%.
- **Illness and medicine**
  - An untreated sick animal has a 15% chance of dying each month.
  - One dose of medicine cures one sick animal.
- **Accident and health probability model**
  - Every animal goes through an independent Bernoulli trial each month using its group's accident risk from the table above.
  - Monthly accident deaths follow a binomial distribution with an expected value of `n * p` (for example, 40 fish average `40 * 0.0015 = 0.06` deaths a month).
  - Starvation, illness deaths, recoveries, and new illnesses all use the same Bernoulli trial model.
- **Random events**
  - Storm cuts gathered food in half and raises illness risk.
  - Calm seas give extra food.
  - Rain spoils 10-20% of stored food.
  - Healing herbs add 1 medicine.
- **Crowding**
  - Going over 30 animals adds 0.2% to the illness chance for each extra animal.
- **Releasing animals**
  - Fish and birds can be released to save food and space.
  - Mammals cannot be released, and you can never release the last male or female of a species.
- **Fair births at capacity**
  - Mothers are checked in random order when the ark is almost full so one species is not always left out.
  - The monthly report prints how many babies could not be born.
- **Monthly report and status line**
  - Each month prints random events, food gathered and eaten, deaths and their cause, new illnesses, recoveries, and births.
  - The status line updates right before every menu.
- **Census**
  - The bottom of the inventory lists the female and male count for all 6 species.
- **Score**
  - Calculated as `(20 per month + 10 per animal aboard - 15 per death + 500 for winning) * multiplier`.
- **Safe saving**
  - The program asks if you want to continue a saved voyage on startup.
  - Damaged save files are reported and ignored instead of being half-loaded.
- **Input validation**
  - Prompts repeat until they get a valid answer, and closed input exits the program.

## Design Decisions

- **"All animals intact"** means every species still has at least one male and one female at month 36. The 10B update lets animals die, so it cannot mean zero deaths.
- **"Cannot reproduce"** means a species has no males or no females left. Hitting 50 animals only pauses births and does not end the game.
- **"In heat"** means a female whose age is a positive multiple of her group's birth interval. First births happen at month 6 for fish, month 9 for birds, and month 12 for mammals and fish. Newborns start at 0 months old with a random gender.
- **Deaths happen before births** so space freed by a death can go to a newborn that month. A lost species ends the voyage before any births happen.
- **New illnesses cannot kill on the same month** so the player always has a turn to treat a sick animal.
- **Inventory order** groups animals by species from oldest to youngest. Treating and releasing use those same numbers.
- **Month counter** starts at 0 and the win happens at the end of month 36.
- **Quit (option 3)** asks if you want to save before exiting.
- **Random number state is not saved** so a reloaded voyage generates new random outcomes.

## Files

| File | Purpose |
|---|---|
| `src/Animal.h`, `src/Animal.cpp` | Abstract `Animal` class, `Mammal`/`Bird`/`Fish` groups, 6 species classes, and a factory function by name |
| `src/Ark.h`, `src/Ark.cpp` | Game rules for monthly updates, player actions, win/loss checks, and save/load (no console I/O) |
| `src/Game.h`, `src/Game.cpp` | Console interface for menus, input validation, and messages |
| `src/main.cpp` | Entry point |
| `CMakeLists.txt` | Optional CMake build file |
| `SAMPLE_RUN.txt` | Complete sample run of the program |

- Inheritance: `Animal` (abstract) -> `Mammal` (`Cat`, `Dog`), `Fish` (`Goldfish`, `Shark`), `Bird` (`Eagle`, `Parakeet`).
- Ownership: `Game` owns `Ark`, and `Ark` stores animals in a `std::vector<std::unique_ptr<Animal>>`.

## Save File Format

```
NOAHS_ARK_SAVE 1               tag and format version
1 12 890 2 0 10 0 0            difficulty (0-2), month, food, medicine, half rations (0/1), born, died, released
22                             number of animals (0-50)
female cat 12 0                gender, species, age, sick (0/1) - one line per animal
```

- The file is rejected if any value is missing or out of range, or if an animal is older than the current month.

## Testing

- **Compilers and sanitizers**
  - Built with no warnings on `g++` and `clang++` across C++11, 14, 17, and 20 using `-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Werror`.
  - Passed AddressSanitizer and UndefinedBehaviorSanitizer with no errors.
- **Input checks**
  - Tested scripted runs with letters, out-of-range numbers, extra words, blank lines, and closed input.
- **Save files**
  - Checked that saving and reloading brings back the exact same voyage.
  - Tested 19 damaged save files (wrong tag, out-of-range values, unknown species, truncated files, and binary data) to confirm they are rejected.
  - Checked that files with Windows line endings load without issues.
- **Manual save cases**
  - Confirmed births stop at 50 animals, releasing blocks mammals and the last of a gender, treating uses 1 dose, month 36 triggers a win, and losing the last male ends the game right away.
- **Random stress runs**
  - Ran 900 random voyages under sanitizers and saved, reloaded, and resaved after every month with identical results and no population over 50.
- **Balance testing (thousands of simulated voyages per difficulty)**
  - Easy with no player input wins about 47% of the time.
  - Normal with careful play wins about 79% of the time.
  - Hard with careful play wins about 57% of the time.
  - Accidents average about 1 death per voyage.

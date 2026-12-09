// CIS142 Introduction to C++ Fall 2026
// Program #10: The Noah's Ark Inventory Application (10B Update)
// Author: Tee Soe
// Date Due: 12/11/2026
//
// Tracks the animals on Noah's ark as they age, breed, fall ill and die. The player wins by keeping all
// six species able to breed for 36 months without the ark ever holding more than 50 animals.

#include <iostream>

#include "Game.h"

int main()
{
    Game game;
    game.run();
    std::cout << "Goodbye!\n";
    return 0;
}

// CIS142 Introduction to C++ Fall 2026
// Program #10: The Noah's Ark Inventory Application (10B Update)
// Author: Tee Soe
// Date Due: 12/11/2026
//
// Game.h - Console interface: menus, input and messages. The rules live in Ark.

#ifndef GAME_H
#define GAME_H

#include "Ark.h"

class Game {
public:
    void run();   // plays voyages until the player quits

private:
    void startVoyage();   // continues the saved voyage or starts a new one
    bool playVoyage();    // false if the player quits before the voyage ends
    void showMenu() const;
    void showInventory() const;
    void treatAnimal();
    void releaseAnimal();
    void saveVoyage() const;
    void showResult() const;

    Ark ark;
};

#endif

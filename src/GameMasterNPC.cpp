/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#include "GameMasterNPC.hpp"

#include <iostream>

void GameMasterNPC::speak() {
  std::cout << "Welcome to the infamous trivia room! "
            << "Can you beat my puzzle?\n"
            << std::endl;
}

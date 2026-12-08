/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#include "HealerNPC.hpp"

#include <iostream>
#include <memory>

HealerNPC::HealerNPC(std::string name, int hearts) : NPCBase(name, hearts) {}

void HealerNPC::speak() {
  std::cout << "Healer: Welcome, traveler. If you solve "
            << "this puzzle I will restore 1 heart." << std::endl;
}

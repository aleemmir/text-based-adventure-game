/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#include "GhostNPC.hpp"

#include <iostream>

GhostNPC::GhostNPC(std::string name, int hearts) : NPCBase(name, hearts) {}

void GhostNPC::speak() {
  if (killer) {
    std::cout << "Continue at your own peril!" << std::endl;
  } else {
    std::cout << "Welcome traveler! "
                 "Can you solve my puzzle?"
              << std::endl;
  }
}

void GhostNPC::onPuzzleAccepted(Player* player) {
  if (killer && player) {
    kill(player);
  }
}

void GhostNPC::kill(Player* player) {
  while (player->getIsAlive()) {
    player->damage();
  }
  std::cout << "You have been killed by the killer ghost!" << "\n";
}

void GhostNPC::setKiller(bool newKiller) { killer = newKiller; }

bool GhostNPC::getKiller() { return killer; }

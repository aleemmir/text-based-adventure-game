/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#include "SyringeItem.hpp"

#include <iostream>
#include <utility>

#include "Player.hpp"

SyringeItem::SyringeItem(std::string name, std::string description)
    : ItemBase(std::move(name), std::move(description)), MillilitersOfMud(10) {}

void SyringeItem::display() const {
  std::cout << "Name: " << getName() << ", "
  << "Description: " << getDescription() << "It contains " <<
  MillilitersOfMud << " milliliters of mud" << "\n";
}

void SyringeItem::action() {
  if (!usedSyringe) {
    std::cout << "You have restored 1 heart." << std::endl;
  }
}

void SyringeItem::playerAction(Player* player) {
  if (player == nullptr) {
    std::cout << "\nNULL" << std::endl;
    return;
  }

  if (usedSyringe) {
    std::cout << "\nYou have already used the syringe!" << std::endl;
    return;
  }

  if (player->heal()) {
    usedSyringe = true;
  }
  std::cout << "\nCurrent hearts: " << player->getHearts() << std::endl;
}

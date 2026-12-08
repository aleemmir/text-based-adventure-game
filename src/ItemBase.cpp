/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#include "ItemBase.hpp"

#include <iostream>
#include <string>

#include "Player.hpp"

std::string ItemBase::getName() const { return name_; }
std::string ItemBase::getDescription() const { return description_; }

void ItemBase::display() const {
  std::cout << "Name: " << getName() << ", "
            << "Description: " << getDescription() << "\n";
}

void ItemBase::playerAction(Player* player) { action(); }

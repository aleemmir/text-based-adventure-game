/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#include "NPCBase.hpp"

#include <iostream>

#include "Player.hpp"

std::string NPCBase::getName() { return name_; }
int NPCBase::getHearts() { return hearts_; }

void NPCBase::display() {
  std::cout << "\nNPC Name: " << getName() << "\nNPC Hearts: " << getHearts()
            << "\n";
}

void NPCBase::setItem(std::unique_ptr<ItemBase> newItem) {
  item = std::move(newItem);
}

void NPCBase::giveItem(Player* player) {
  if (!player) {
    return;
  }

  if (!item) {
    std::cout << "This NPC has no item to give.\n";
    return;
  }

  const std::string itemName = item->getName();
  player->getInventory().addItem(move(item));
  std::cout << "Player has taken " << itemName << "." << "\n";
}

/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#include "HealingRoom.hpp"

#include <iostream>
#include <string>
#include <vector>

const std::vector<std::string> HealingRoom::healMessages_ = {
    "A warm glow from the crystals mends your wounds.",
    "The cave spring's mist soothes your aches.",
    "You catch your breath and feel a little stronger.",
    "Soft moss beneath your feet hums with healing energy.",
    "A gentle breeze carries the scent of medicinal herbs."};

void HealingRoom::onTurnPassed(Player* player) {
  bool cannotHeal = player ==  nullptr || hasHealed_ ||
  player->getIsMaxHealth();

  if (cannotHeal) {
    return;
  }

  if (hasHealed_) {
    std::cout << "The healing energy is all used up. " <<
    "No health restores left.\n" << std::endl;
  }

  const int lastIndex = static_cast<int>(healMessages_.size()) - 1;
  std::cout <<
    healMessages_.at(randomInt_.makeRandInt(0, lastIndex)) << "\n";
  player->heal();
  hasHealed_ = true;
  std::cout << "\nThis room has restored 1 heart! " <<
  "It's healing is now empty.\n" << std::endl;
}

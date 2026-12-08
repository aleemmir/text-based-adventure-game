/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#include "TimedRoom.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

const std::vector<std::string> TimedRoom::damageMessages_ = {
    "The cave's shadows steal a heart!",
    "A ghostly chill drains your strength!",
    "The crystals unleash a painful pulse!",
    "The cavern's curse takes its toll!",
    "A sharp tremor leaves you weakened!"};

void TimedRoom::onTurnPassed(Player* player) {
  if (!player || !player->getIsAlive()) {
    return;
  }

  remainingTurnsToDamage_ -= 1;

  if (remainingTurnsToDamage_ < 1) {
    const int lastIndex = static_cast<int>(damageMessages_.size()) - 1;
    std::cout << damageMessages_.at(randomInt_.makeRandInt(0, lastIndex))
              << "\n";
    player->damage();
    resetTurns();
  } else {
    std::cout << remainingTurnsToDamage_ << " turns until damage.\n";
  }
}

void TimedRoom::resetTurns() { remainingTurnsToDamage_ = MAXTURNSTODAMAGE_; }

int TimedRoom::getRemainingTurnsToDamage() { return remainingTurnsToDamage_; }

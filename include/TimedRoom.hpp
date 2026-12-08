/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#ifndef TIMEDROOM_HPP
#define TIMEDROOM_HPP

#include <memory>
#include <string>
#include <vector>

#include "GhostNPC.hpp"
#include "RandInt.hpp"
#include "RiddlePuzzle.hpp"
#include "RoomBase.hpp"
#include "WatchItem.hpp"

/**
 * @class TimedRoom TimedRoom.hpp "TimedRoom.hpp"
 * @brief A room where every so many turns hearts are removed
 */
class TimedRoom : public RoomBase {
 public:
  TimedRoom(std::string title, std::string description)
      : RoomBase(title, description) {}

  void resetTurns();
  void onTurnPassed(Player* player) override;
  int getRemainingTurnsToDamage();

 private:
  const int MAXTURNSTODAMAGE_ = 3;
  int remainingTurnsToDamage_ = MAXTURNSTODAMAGE_;
  static const std::vector<std::string> damageMessages_;
  RandInt randomInt_;
};

#endif

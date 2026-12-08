/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#ifndef TIMEDROOM_H_INCLUDED
#define TIMEDROOM_H_INCLUDED

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "RoomFactory.hpp"
#include "TimedRoom.hpp"
#include "RandInt.hpp"

/**
 * @brief A factory for creating timed rooms.
 * @see TimedRoom
 * @see RoomFactory
 */
class TimedRoomFactory : public RoomFactory {
 public:
 /**
  * @brief Constructs a timed room factory.
  */
  TimedRoomFactory();

  std::vector<std::shared_ptr<RoomBase>> createRooms(
      int numberOfRooms) override;

 private:
  std::vector<std::pair<std::string, std::string>> nameDescPairs;
  RandInt randomInt;
};

#endif

/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#ifndef HEALINGROOM_H_INCLUDED
#define HEALINGROOM_H_INCLUDED

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "HealingRoom.hpp"
#include "RoomFactory.hpp"

/**
 * @brief A factory for creating healing rooms.
 * @see HealingRoom
 * @see RoomFactory
 */
class HealingRoomFactory : public RoomFactory {
 public:
 /**
  * @brief Constructs a healing room factory.
  */
  HealingRoomFactory();

  std::vector<std::shared_ptr<RoomBase>> createRooms(
      int numberOfRooms) override;

 private:
  std::vector<std::pair<std::string, std::string>> nameDescPairs;
  RandInt randomInt;
};

#endif

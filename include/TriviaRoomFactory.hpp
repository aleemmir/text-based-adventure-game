/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#ifndef TRIVIAROOM_H_INCLUDED
#define TRIVIAROOM_H_INCLUDED

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "RoomFactory.hpp"
#include "TriviaRoom.hpp"
#include "RandInt.hpp"

/**
 * @brief A factory for creating trivia rooms.
 * @see TriviaRoom
 * @see RoomFactory
 */
class TriviaRoomFactory : public RoomFactory {
 public:
 /**
  * @brief Constructs a trivia room factory.
  */
  TriviaRoomFactory();

  std::vector<std::shared_ptr<RoomBase>> createRooms(
      int numberOfRooms) override;

 private:
  std::vector<std::pair<std::string, std::string>> nameDescPairs;
  RandInt randomInt;
};

#endif

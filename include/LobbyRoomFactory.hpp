/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#ifndef LOBBYROOM_H_INCLUDED
#define LOBBYROOM_H_INCLUDED

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "LobbyRoom.hpp"
#include "RoomBase.hpp"
#include "RoomFactory.hpp"

/**
 * @brief A factory for creating lobby rooms.
 * @see LobbyRoom
 * @see RoomFactory
 */
class LobbyRoomFactory : public RoomFactory {
 public:
 /**
  * @brief Constructs a lobby room factory.
  */
  LobbyRoomFactory();

  std::vector<std::shared_ptr<RoomBase>> createRooms(
      int numberOfRooms) override;

 private:
  std::vector<std::pair<std::string, std::string>> nameDescPairs;
};

#endif

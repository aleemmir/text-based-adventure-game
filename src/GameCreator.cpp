/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#include "GameCreator.hpp"

#include <stdexcept>

#include "HealingRoomFactory.hpp"
#include "LobbyRoomFactory.hpp"
#include "TimedRoomFactory.hpp"
#include "TriviaRoomFactory.hpp"

GameCreator::GameCreator() { setupGame(); }

// to control order of creation
void GameCreator::setupGame() {
  createRooms();
  createPlayer();
  setupRooms();
  setupPlayer();
}

void GameCreator::setupRooms() {
  auto tempLobbyRoom = getLobbyRoom();
  if (!tempLobbyRoom) {
    throw std::logic_error(
        "DEVELOPER ERROR: make sure the lobby room is both created and "
        "returned.");
  }

  // connect lobby room to other rooms
  for (const auto& tempRoom : rooms) {
    if (tempRoom == tempLobbyRoom) {
      continue;
    }
    tempLobbyRoom->connectTo(tempRoom);
    tempRoom->connectTo(tempLobbyRoom);
  }
}

void GameCreator::setupPlayer() {
  lobbyRoom = getLobbyRoom();
  player->setCurrentRoom(lobbyRoom);
}

void GameCreator::createPlayer() {
  int hearts = 3;
  player = std::make_shared<Player>(hearts);
}

void GameCreator::createRooms() {
  std::vector<std::pair<std::unique_ptr<RoomFactory>, int>>
      roomFactoryCountPairs;
  roomFactoryCountPairs.emplace_back(std::make_unique<HealingRoomFactory>(),
                                     NUMBER_OF_HEALINGROOMS);
  roomFactoryCountPairs.emplace_back(std::make_unique<TriviaRoomFactory>(),
                                     NUMBER_OF_TRIVIAROOMS);
  roomFactoryCountPairs.emplace_back(std::make_unique<TimedRoomFactory>(),
                                     NUMBER_OF_TIMEDROOMS);
  roomFactoryCountPairs.emplace_back(std::make_unique<LobbyRoomFactory>(),
                                     NUMBER_OF_LOBBYROOMS);

  for (size_t i = 0; i < roomFactoryCountPairs.size(); i++) {
    auto& tempRoom = roomFactoryCountPairs.at(i).first;
    int tempNumberRooms = roomFactoryCountPairs.at(i).second;
    auto tempRooms = tempRoom->createRooms(tempNumberRooms);
    rooms.insert(rooms.end(), tempRooms.begin(), tempRooms.end());
  }
}

std::shared_ptr<Player> GameCreator::getPlayer() { return player; }

std::vector<std::shared_ptr<RoomBase>> GameCreator::getRooms() { return rooms; }

std::shared_ptr<LobbyRoom> GameCreator::getLobbyRoom() {
  if (!lobbyRoom) {
    for (auto& room : rooms) {
      auto tempLobbyRoom = std::dynamic_pointer_cast<LobbyRoom>(room);
      if (!tempLobbyRoom) {
        continue;
      } else {
        lobbyRoom = tempLobbyRoom;
        break;
      }
    }
  }

  return lobbyRoom;
}

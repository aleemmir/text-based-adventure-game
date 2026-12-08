/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#ifndef GAMECREATOR_H_INCLUDED
#define GAMECREATOR_H_INCLUDED

#include <memory>
#include <vector>

#include "DumbNPC.hpp"
#include "EndPuzzle.hpp"
#include "GameMasterNPC.hpp"
#include "GhostNPC.hpp"
#include "HealerNPC.hpp"
#include "LobbyRoom.hpp"
#include "Player.hpp"
#include "RiddlePuzzle.hpp"
#include "RoomBase.hpp"
#include "TimedRoom.hpp"
#include "TriviaPuzzle.hpp"
#include "TriviaRoom.hpp"

// TODO(Dax): any benefit from making static?

/**
 * @brief Builds the player and the rooms that make up the game.
 * @see GameController
 * @see Player
 * @see RoomBase
 */
class GameCreator {
 public:
 /**
  * @brief Contrusts a GameCreator and sets up the game.
  */
  GameCreator();
  ~GameCreator() = default;

  std::shared_ptr<Player> getPlayer();
  std::vector<std::shared_ptr<RoomBase>> getRooms();
  // TODO(anyone): npc.

 private:
  // NOTE: Lobby room should always be 1. Others can change.
  const int NUMBER_OF_LOBBYROOMS = 1;
  const int NUMBER_OF_TRIVIAROOMS = 5;
  const int NUMBER_OF_TIMEDROOMS = 4;
  const int NUMBER_OF_HEALINGROOMS = 5;

  std::shared_ptr<Player> player;
  std::shared_ptr<LobbyRoom> lobbyRoom;
  std::vector<std::shared_ptr<RoomBase>> rooms;

  /**
   * @brief Sets up the whole game.
   */
  void setupGame();

  /**
   * @brief Sets up the rooms.
   */
  void setupRooms();

  /**
   * @brief Sets up the player.
   */
  void setupPlayer();

  /**
   * @brief Constructs the rooms and adds them to the list of rooms.
   */
  void createRooms();

  /**
   * @brief Constructs the player.
   */
  void createPlayer();
  std::shared_ptr<LobbyRoom> getLobbyRoom();
};

#endif

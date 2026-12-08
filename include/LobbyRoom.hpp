/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#ifndef LOBBYROOM_HPP
#define LOBBYROOM_HPP

#include <memory>
#include <string>

#include "GameRules.hpp"
#include "ItemBase.hpp"
#include "Player.hpp"
#include "RoomBase.hpp"

/**
 * @class LobbyRoom LobbyRoom.hpp "LobbyRoom.hpp"
 * @brief The room that all other rooms are connected to
 */
class LobbyRoom : public RoomBase {
 public:
  LobbyRoom(std::string title, std::string description)
      : RoomBase(title, description) {}

  bool exitPuzzleCompleted(std::unique_ptr<PuzzleBase> puzzle);

  void onTurnPassed(Player* player) override;

 private:
  GameRules gameRules_;
};

#endif

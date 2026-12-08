/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#ifndef GAMECONTROLLER_H_INCLUDED
#define GAMECONTROLLER_H_INCLUDED

#include <memory>
#include <vector>

#include "Command.hpp"
#include "GameAction.hpp"
#include "GamePresenter.hpp"
#include "GameRules.hpp"
#include "Player.hpp"
#include "RoomBase.hpp"
#include "UserInput.hpp"

/**
 * @brief Runs the game from start to finish.
 * @see Player
 * @see RoomBase
 * @see UserInput
 * @see GameRules
 * @see GamePresenter
 */
class GameController {
 protected:
  std::shared_ptr<Player> player;
  Command commands;
  std::vector<std::shared_ptr<RoomBase>> rooms;
  std::unique_ptr<UserInput> userInput;
  std::unique_ptr<GameRules> gameRules;
  std::unique_ptr<GamePresenter> gamePresenter;
  std::vector<std::unique_ptr<GameAction>> actions;

  /**
   * @brief Plays one turn of the game.
   * Shows the players choices, reads their selection and does
   * the matching action.
   */
  void playTurn();

  enum class TurnChoice {
    LookAround = 1,
    EnterRoom,
    TalkToNPC,
    UseItemInventory,
    Help,
    Count  // keep last
  };
  const int NUMBER_OF_USER_INPUTS = static_cast<int>(TurnChoice::Count) - 1;

 public:
  /**
   * @brief Constructs a GameController.
   */
  GameController();

  /**
   * @brief Runs the game until it ends.
   */
  void playGame();

  /**
   * @brief Lets the player attempt the puzzle in the current room.
   */
  void playPuzzle();
};

#endif

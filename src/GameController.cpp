/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#include "GameController.hpp"

#include <iostream>

#include "GameCreator.hpp"

using std::cout;

GameController::GameController()
    : userInput(std::make_unique<UserInput>()),
      gamePresenter(std::make_unique<GamePresenter>()),
      gameRules(std::make_unique<GameRules>()) {
  actions.emplace_back(std::make_unique<LookAround>());
  actions.emplace_back(std::make_unique<EnterRoom>());
  actions.emplace_back(std::make_unique<TalkToNPC>());
  actions.emplace_back(std::make_unique<UseItemInInventory>());
  actions.emplace_back(std::make_unique<Help>());

  GameCreator gameCreator;
  player = gameCreator.getPlayer();
  rooms = gameCreator.getRooms();
}

void GameController::playPuzzle() {
  auto room = player->getCurrentRoom();
  auto* puzzle = room->getPuzzle();

  if (!puzzle) {
    cout << "No puzzle to interact with here" << "\n";
    return;
  }

  if (gameRules->isAttemptingFinalPuzzle(player.get())) {
    if (gameRules->isAllowedToAttemptFinalPuzzle(player.get()) == false) {
      gamePresenter->printNotAllowedToAttemptEndPuzzle();
      return;
    }
  }

  puzzle->displayInstructions();
  puzzle->interact(player.get(), *userInput);
}

void GameController::playGame() {
  gamePresenter->clearScreen();
  gamePresenter->displaySpawnInstructions();
  gamePresenter->displaySpawned();

  // main loop
  while (!(gameRules->isGameOver(player.get()))) {
    playTurn();
  }

  // end
  gamePresenter->printGameOver();
}

void GameController::playTurn() {
  player->display();
  gamePresenter->printCommandChoices();
  gamePresenter->printPromtUserForInput();
  TurnChoice userChoice =
      static_cast<TurnChoice>(userInput->validateInput(NUMBER_OF_USER_INPUTS));
  gamePresenter->clearScreen();

  GameActionContext context{
    *player, commands, *userInput, *gamePresenter, *this};
  const std::size_t actionIndex = static_cast<std::size_t>(userChoice) - 1;
  if (!actions.at(actionIndex)->action(&context)) {
    return;
  }

  // for room specific actions on turn end (e.g. TimedRoom)
  if (auto room = player->getCurrentRoom()) {
    room->onTurnPassed(player.get());
  }

  // notify player of rules met (e.g. sufficient items count)
  if (gameRules->hasSufficientInventorySize(player.get())) {
    gamePresenter->printhasSufficientInventorySize();
  }
}

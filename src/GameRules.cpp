/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#include "GameRules.hpp"

#include "EndPuzzle.hpp"
#include "LobbyRoom.hpp"
#include "PuzzleBase.hpp"

bool GameRules::isGameOver(Player* player) {
  auto* puzzle = player->getCurrentRoom()->getPuzzle();

  if (player->getIsAlive() == false) {
    gamePresenter.printPlayerDied();
    return true;
  } else if (puzzle->getIsSolved() && dynamic_cast<EndPuzzle*>(puzzle)) {
    return true;
  }
  return false;
}

bool GameRules::isAttemptingFinalPuzzle(Player* player) {
  auto currentRoom = player->getCurrentRoom();
  auto currentPuzzle = currentRoom->getPuzzle();
  bool isLobbyRoom = dynamic_cast<LobbyRoom*>(currentRoom.get());
  bool isEndPuzzle = dynamic_cast<EndPuzzle*>(currentPuzzle);

  if (isLobbyRoom && isEndPuzzle) {
    return true;
  }

  return false;
}

bool GameRules::isAllowedToAttemptFinalPuzzle(Player* player) {
  // could add more conditions (if more later)
  return hasSufficientInventorySize(player);
}

bool GameRules::hasSufficientInventorySize(Player* player) {
  bool inventoryLargeEnough =
      player->getInventory().getItems().size() >= MINIMUM_INVENTORY_SIZE;

  if (inventoryLargeEnough) {
    return true;
  }

  return false;
}

int GameRules::getMinimumInventorySize() const {
  return MINIMUM_INVENTORY_SIZE;
}

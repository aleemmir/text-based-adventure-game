/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#include "LobbyRoom.hpp"

#include <iostream>
#include <utility>

#include "PuzzleBase.hpp"

using std::cout, std::move;

bool LobbyRoom::exitPuzzleCompleted(std::unique_ptr<PuzzleBase> puzzle) {
  return puzzle->getIsSolved();
}

void LobbyRoom::onTurnPassed(Player* player) {
  if (player == nullptr) {
    return;
  }

  if (gameRules_.hasSufficientInventorySize(player) == false) {
    int itemsNeeded =
        gameRules_.getMinimumInventorySize() -
        static_cast<int>(player->getInventory().getItems().size());
    cout << "You still need " << itemsNeeded
         << " more items before you can attempt the exit.\n";
  }
}

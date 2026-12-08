/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#ifndef GAMERULES_H_INCLUDED
#define GAMERULES_H_INCLUDED

#include "GamePresenter.hpp"
#include "Player.hpp"
/**
 * @class GameRules GameRules.hpp "GameRules.hpp"
 * @brief Handles the rules for the game
 */
class GameRules {
 private:
  const int MINIMUM_INVENTORY_SIZE = 3;
  GamePresenter gamePresenter;

 public:
  bool isGameOver(Player* player);
  bool isAttemptingFinalPuzzle(Player* player);
  bool isAllowedToAttemptFinalPuzzle(Player* player);
  bool hasSufficientInventorySize(Player* player);
  int getMinimumInventorySize() const;
};

#endif

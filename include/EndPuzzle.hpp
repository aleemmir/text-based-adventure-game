/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#ifndef ENDPUZZLE_HPP
#define ENDPUZZLE_HPP
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "ItemBase.hpp"
#include "PuzzleBase.hpp"
#include "UserInput.hpp"

/**
 * @class EndPuzzle EndPuzzle.hpp "EndPuzzle.hpp"
 * @brief A puzzle where changing the arrangement of items is used to solve
 */
class EndPuzzle : public PuzzleBase {
 public:
  explicit EndPuzzle(std::vector<std::unique_ptr<ItemBase>> items);

  void displayInstructions() override;
  bool getIsSolved() override;
  void interact(Player* player, const UserInput& userInput) override;

  void hint();
  void printFormattedItems(int nItems);
  bool printAndAcceptUserChoices(const UserInput& userInput, int nItems);
  int numberCorrect();
  void askAndSwap(const UserInput& userInput, int nItems);

 private:
  std::vector<std::unique_ptr<ItemBase>> currentItems_;
  std::vector<const ItemBase*> desiredItemArrangement_;
};

#endif

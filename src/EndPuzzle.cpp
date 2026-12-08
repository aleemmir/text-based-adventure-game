/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#include "EndPuzzle.hpp"

#include <algorithm>
#include <iostream>
#include <random>
#include <stdexcept>
#include <utility>

#include "GamePresenter.hpp"

using std::vector, std::unique_ptr, std::cout, std::iter_swap, std::shuffle,
    std::mt19937, std::random_device, std::move;

EndPuzzle::EndPuzzle(vector<unique_ptr<ItemBase>> items)
    : PuzzleBase(), currentItems_(move(items)) {
  if (currentItems_.size() <= 1) {
    throw std::invalid_argument(
        "DEVELOPER ERROR: EndPuzzle requires at least two items.");
  }

  for (const auto& item : currentItems_) {
    desiredItemArrangement_.push_back(item.get());
  }

  // shuffle until not solved
  static random_device rd;
  static mt19937 rng(rd());
  do {
    shuffle(currentItems_.begin(), currentItems_.end(), rng);
  } while (currentItems_.size() > 1 && getIsSolved());
}

void EndPuzzle::interact(Player* player, const UserInput& userInput) {
  // current and disired will have the same size
  int nItems = currentItems_.size();
  GamePresenter gamePresenter;

  while (!getIsSolved()) {
    gamePresenter.clearScreen();
    // displayInstructions();
    printFormattedItems(nItems);
    if (!printAndAcceptUserChoices(userInput, nItems)) {
      return;
    }
  }

  setIsSolved(true);
  cout << "success" << "\n";
}

bool EndPuzzle::printAndAcceptUserChoices(const UserInput& userInput,
                                          int nItems) {
  cout << "\n1) Swap 2 items.";
  cout << "\n2) Hint.";
  cout << "\n3) Exit puzzle." << "\n";
  int usrChoice = userInput.validateInput(3);

  // NOTE: No default bc validateInput handles.
  switch (usrChoice) {
    case 1:
      askAndSwap(userInput, nItems);
      break;

    case 2:
      hint();
      break;

    case 3:
      return false;
  }

  userInput.waitForInput();
  return true;
}

void EndPuzzle::printFormattedItems(int nItems) {
  cout << "Items to arrange:" << "\n";
  cout << "Correct (currently): " << EndPuzzle::numberCorrect() << "/ "
       << nItems << "\n\n";

  for (size_t i = 0; i < nItems; i++) {
    const auto& item = currentItems_.at(i);
    cout << "idx: [" << i + 1 << "]" << " - ";
    item->display();
  }
}

int EndPuzzle::numberCorrect() {
  if (currentItems_.size() != desiredItemArrangement_.size()) return 0;

  int count = 0;
  for (size_t i = 0; i < currentItems_.size(); i++)
    if (currentItems_[i].get() == desiredItemArrangement_[i]) count++;

  return count;
}

void EndPuzzle::askAndSwap(const UserInput& userInput, int nItems) {
  cout << "Select first item by idx to swap: " << "\n";
  int usrChoiceIdx1 = userInput.validateInput(nItems) - 1;
  cout << "Select second item by idx to swap: " << "\n";
  int usrChoiceIdx2 = userInput.validateInput(nItems) - 1;

  iter_swap(currentItems_.begin() + usrChoiceIdx1,
            currentItems_.begin() + usrChoiceIdx2);

  cout << "Swap done!: " << "\n";
}

bool EndPuzzle::getIsSolved() {
  bool solved = true;
  for (size_t i = 0; i < currentItems_.size(); i++)
    if (currentItems_[i].get() != desiredItemArrangement_[i]) solved = false;
  return solved;
}

void EndPuzzle::hint() {
  cout << "\nHint: \nThe correct order is:" << "\n";
  for (size_t i = 0; i < desiredItemArrangement_.size(); i++) {
    cout << i + 1 << ") -- ";
    const auto& item = desiredItemArrangement_.at(i);
    item->display();
    cout << "\n";
  }
}

void EndPuzzle::displayInstructions() {
  cout << "\nPuzzle Instructions: \n"
       << "Switch items by their indices until you get the correct order."
       << "\n\n";
}

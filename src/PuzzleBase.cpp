/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#include "PuzzleBase.hpp"

#include <iostream>

PuzzleBase::PuzzleBase() : attempts(0), failed(false) {}

PuzzleBase::PuzzleBase(int attempts) : attempts(attempts), failed(false) {}

void PuzzleBase::displayInstructions() {}

bool PuzzleBase::getFailed() { return failed; }

void PuzzleBase::setFailed(bool hasFailed) {
  failed = hasFailed;
  if (hasFailed) {
    std::cout << "\nYou have failed this puzzle!";
  }
}

void PuzzleBase::resetAttempts() {
  attempts = 0;
  failed = false;
}

void PuzzleBase::takeOneHeart(Player* player) {
  if (player) {
    player->damage();
  }

  std::cout << "\nYou have lost a heart!\n";
}

void PuzzleBase::setIsSolved(bool isSolved) { isSolved_ = isSolved; }

bool PuzzleBase::getIsSolved() { return isSolved_; }

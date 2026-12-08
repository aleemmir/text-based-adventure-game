/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#include "NumberPuzzle.hpp"

#include <iostream>
#include <string>

#include "RandInt.hpp"

NumberPuzzle::NumberPuzzle() {
  RandInt randomInt;
  secretNumber = randomInt.makeRandInt(kMin, kMax);
}

NumberPuzzle::NumberPuzzle(int secretNumber) : secretNumber(secretNumber) {}

void NumberPuzzle::killPlayer(Player* player) {
  while (player != nullptr && player->getIsAlive()) {
    takeOneHeart(player);
  }

  std::cout << "\n";
  std::cout << "You have failed this puzzle!" << "\n";
  std::cout << "The number puzzle takes all of your hearts" << "\n";
  std::cout << "\n";
}

bool NumberPuzzle::getIsSolved() { return PuzzleBase::getIsSolved(); }

void NumberPuzzle::displayInstructions() {
    std::cout << "-----Number Puzzle-----" << std::endl;
    std::cout << "I'm thinking of a number from " << kMin << " to " << kMax
              << "." << std::endl;
    std::cout << "Attempts remaining: " << (guessAttempts - attempts)
              << std::endl;
}

bool NumberPuzzle::parseGuess(const std::string& text, int* guess) {
  try {
    std::size_t used = 0;
    int value = std::stoi(text, &used);
    if (used != text.size() || value < kMin || value > kMax) {
      return false;
    }
    *guess = value;
    return true;
  } catch (const std::exception&) {
    return false;
  }
}

void NumberPuzzle::interact(Player* player, const UserInput& userInput) {
  if (getIsSolved()) {
    std::cout << "This puzzle has already been solved!" << std::endl;
    return;
  }
  if (getFailed()) {
    if (player == nullptr || !player->getIsAlive()) {
      std::cout << "You have already run out of attempts for this puzzle."
                << std::endl;
      return;
    }
    resetAttempts();
    std::cout << "Attempts reset. Attempts remaining: " << guessAttempts
              << std::endl;
  }

  while (!getIsSolved() && !getFailed()) {
    std::string text;
    const std::string prompt = "\nEnter your guess: ";
    if (!userInput.readStringInput(&prompt, &text)) {
      return;
    }

    int guess = 0;
    if (!parseGuess(text, &guess)) {
      std::cout << "Please enter a whole number from " << kMin << " to " << kMax
                << "." << std::endl;
      continue;
    }

    if (guess == secretNumber) {
      std::cout << "\nCorrect! You solved the puzzle." << std::endl;
      setIsSolved(true);
      return;
    }

    ++attempts;
    std::cout << "\nToo " << (guess < secretNumber ? "low" : "high") << "."
              << std::endl;

        if (attempts >= guessAttempts) {
            setFailed(true);
            killPlayer(player);
            std::cout << "\nYou ran out of attempts! The number was "
                      << secretNumber << "." << std::endl;
        } else {
            std::cout << "Attempts remaining: " << (guessAttempts - attempts)
                      << std::endl;
        }
    }
}

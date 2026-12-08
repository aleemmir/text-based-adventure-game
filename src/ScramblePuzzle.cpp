/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#include "ScramblePuzzle.hpp"

#include <iostream>

ScramblePuzzle::ScramblePuzzle(int scrambleIndex)
    : scrambleIndex(scrambleIndex) {
  scrambles.push_back({"EHRICURAN", "hurricane", "Windy natural disaster"});
  scrambles.push_back(
      {"UTHOSEGIL", "lighthouse", "Building used to guide ships"});
  scrambles.push_back(
      {"VYISTUINER", "university", "Place for higher education"});
  scrambles.push_back({"PARIAENL", "airplane", "You fly in these for travel"});
  scrambles.push_back({"ITUGRA", "guitar", "Musical instrument"});

  currentScramble = scrambles.at(scrambleIndex);
}

void ScramblePuzzle::displayInstructions() {
  std::cout << "\n-------Scramble Puzzle-------" << std::endl;
  std::cout << "Clue: " << currentScramble.clue << std::endl;
  std::cout << "Scrambled word: " << currentScramble.scrambledWord << std::endl;
  std::cout << "Attempts remaining: " << (maxAttempts - attempts) << std::endl;
}

void ScramblePuzzle::interact(Player* player, const UserInput& userInput) {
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
    std::cout << "Attempts reset. Attempts remaining: " << maxAttempts
              << std::endl;
  }

  while (!getIsSolved()) {
    std::string playerAnswer;
    const std::string prompt = "Enter your answer: ";
    if (!userInput.readStringInput(&prompt, &playerAnswer)) {
      return;
    }

    if (playerAnswer == currentScramble.correctAnswer) {
      std::cout << "\nCorrect! You solved the puzzle." << std::endl;
      setIsSolved(true);
    } else {
      attempts++;
      std::cout << "\nIncorrect" << std::endl;

      if (attempts >= maxAttempts) {
        setFailed(true);
        takeOneHeart(player);
        std::cout << "You ran out of attempts!" << std::endl;
        std::cout << "The correct answer was:" << currentScramble.correctAnswer
                  << std::endl;
        break;
      }

      std::cout << "Attempts remaining: " << (maxAttempts - attempts)
                << std::endl;
    }
  }
}

bool ScramblePuzzle::getIsSolved() { return PuzzleBase::getIsSolved(); }

/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#include "RiddlePuzzle.hpp"

#include <iostream>

RiddlePuzzle::RiddlePuzzle(int riddleIndex) : riddleIndex(riddleIndex) {
  setRiddleQuestions();
}

void RiddlePuzzle::interact(Player* player, const UserInput& userInput) {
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
              << "\n"
              << std::endl;
  }

  displayRiddle(riddleIndex);

  std::string playerAnswer;
  const std::string prompt = "Enter your answer: ";
  if (!userInput.readStringInput(&prompt, &playerAnswer)) {
    return;
  }
  std::cout << '\n';

  const std::string& correctAnswer =
      riddleQuestions.at(riddleIndex).riddleAnswer;
  if (playerAnswer != correctAnswer) {
    attempts++;
    if (attempts >= maxAttempts) {
      setFailed(true);
      takeOneHeart(player);
      std::cout << "\nIncorrect. You failed this puzzle!\n" << std::endl;
    } else {
      std::cout << "\nIncorrect. Try this riddle again. Attempts remaining: "
                << (maxAttempts - attempts) << "\n" << std::endl;
    }
    return;
  }

  setIsSolved(true);
  std::cout << "\nCorrect! You solved the riddle!\n" << std::endl;
}

void RiddlePuzzle::displayInstructions() {
  std::cout << "Answer the riddle correctly." << std::endl;
  std::cout << "Attempts remaining: " << maxAttempts << std::endl;
}

bool RiddlePuzzle::getIsSolved() { return PuzzleBase::getIsSolved(); }

void RiddlePuzzle::setRiddleQuestions() {
  riddleQuestions.push_back(
      {"What has keys that open no locks, space, and no room, and you can "
       "enter, but not go outside?",
       "keyboard"});
  riddleQuestions.push_back({"What has hands, but can't clap?", "clock"});
  riddleQuestions.push_back(
      {"I shave every day, but my beard stays the same. What am I?", "barber"});
}

void RiddlePuzzle::displayRiddle(int index) {
  std::cout << "Riddle #" << (index + 1) << ": "
            << riddleQuestions.at(index).riddleText << "\n";
}

/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#include "TriviaPuzzle.hpp"

#include <iostream>
#include <stdexcept>

TriviaPuzzle::TriviaPuzzle(int questionIndex) : questionIndex_(questionIndex) {
  setQuiz();
}

bool TriviaPuzzle::getIsSolved() { return PuzzleBase::getIsSolved(); }

void TriviaPuzzle::interact(Player* player, const UserInput& userInput) {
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
    displayQuestion(questionIndex_);
    std::cout << "Enter the corresponding number to your answer: ";
    const Question& question = quiz[questionIndex_];
    const int choice =
        userInput.validateInput(static_cast<int>(question.options.size()));

    if (choice == static_cast<int>(question.correct_option_index) + 1) {
      std::cout << "\nCorrect!\n" << std::endl;
      setIsSolved(true);
    } else {
      attempts++;
      if (attempts >= maxAttempts) {
        setFailed(true);
        takeOneHeart(player);
        std::cout << "\nIncorrect. You ran out of attempts!\n" << std::endl;
        break;
      }
      std::cout << "\nIncorrect. Try this question again. Attempts remaining: "
                << (maxAttempts - attempts) << "\n"
                << std::endl;
    }
  }
}

void TriviaPuzzle::setQuiz() {
  quiz[0] = {"What is the largest ocean in the world?",
             {"Atlantic", "Indian", "Artic", "Pacific"},
             3};

  quiz[1] = {
      "How many Harry Potter movies are there?", {"8", "7", "9", "6"}, 0};

  quiz[2] = {
      "Who was the 2nd president of the United States",
      {"Barak Obama", "Thomas Jefferson", "George Washington", "John Adams"},
      3};

  quiz[3] = {"Which country won the most FIFA Men's World Cup titles?",
             {"Italy", "France", "Brazil", "Germany"},
             2};

  quiz[4] = {
      "What is the chemical symbol for gold?", {"Gd", "Au", "Go", "Ag"}, 1};
}

void TriviaPuzzle::displayInstructions() {
  std::cout << "\n-------Trivia Puzzle-------" << std::endl;
  std::cout << "Attempts remaining: " << maxAttempts << std::endl;
}

void TriviaPuzzle::displayQuestion(int index) {
  std::cout << "Question: " << quiz[index].text << "\n";
  for (size_t j = 0; j < quiz[index].options.size(); ++j) {
    std::cout << "  " << (j + 1) << ". " << quiz[index].options[j] << "\n";
  }
}

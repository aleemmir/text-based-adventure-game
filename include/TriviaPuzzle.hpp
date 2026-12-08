/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#ifndef TRIVIAPUZZLE_HPP
#define TRIVIAPUZZLE_HPP

#include <array>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "PuzzleBase.hpp"
#include "UserInput.hpp"

/**
 * @brief A trivia puzzle that asks the player a series of questions.
 * @see PuzzleBase
 */
class TriviaPuzzle : public PuzzleBase {
 private:
  /// @brief Contains text, the options, and the index of the correct option.
  struct Question {
    std::string_view text;
    std::array<std::string_view, 4> options;
    std::size_t correct_option_index;
  };
  std::array<Question, 5> quiz;
  int questionIndex_;

 public:
  /**
   * @brief Constructs a trivia puzzle with a given question index.
   * @param questionIndex The index of the question to be asked.
   */
  TriviaPuzzle(int questionIndex);

  /**
   * @brief Reports whether the puzzle has been solved.
   * @return true if the puzzle is solved, false otherwise.
   */
  bool getIsSolved() override;

  /**
   * @brief Handles the player's input for this puzzle.
   * @param userInput The input entered by the player.
   */
  void interact(Player* player, const UserInput& userInput) override;

  /**
   * @brief Displays the instructions for the trivia puzzle.
   */
  void displayInstructions() override;

  /**
   * @brief Displays the question and its options for the trivia puzzle.
   * @param index The index of the question to be displayed.
   */
  void displayQuestion(int index);

  /**
   * @brief Sets the quiz questions and their corresponding options.
   */
  void setQuiz();
};
#endif

/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#ifndef RIDDLEPUZZLE_HPP
#define RIDDLEPUZZLE_HPP

#include <string>
#include <vector>

#include "PuzzleBase.hpp"

/**
 * @brief A puzzle in which the player answers a series of riddles.
 *
 * A RiddlePuzzle holds a list of riddles, each with its text and its
 * answer, and tracks which riddle the palyer is currently on. The puzzle is
 * solved once the player has answered the riddles correctly.
 *
 * @see PuzzleBase
 */
class RiddlePuzzle : public PuzzleBase {
 private:
  /// @brief A single riddle and its answer
  struct RiddleQuestion {
    /// @brief The riddle shown to the player
    std::string riddleText;
    /// @brief The correct answer to the riddle
    std::string riddleAnswer;
  };

  /// @brief All of the riddles in this puzzle.
  std::vector<RiddleQuestion> riddleQuestions;

  /// @brief Index into riddleQuestion the puzzles uses
  int riddleIndex;

 public:
  /**
   * @brief Constructs a RiddlePuzzle
   *
   */
  RiddlePuzzle(int riddleIndex);

  /**
   * @brief Handles the player's input for the current riddle.
   *
   * Checks the player's answer against the current riddle's answer and
   * advances to the next riddle if it is correct.
   *
   * @param userInput The input entered by the player.
   */
  void interact(Player* player, const UserInput& userInput) override;

  /**
   * @brief Prints the instructions for solving the puzzle.
   */
  void displayInstructions() override;

  /**
   * @brief Reports whether the puzzle has been solved.
   * @return true if the puzzle is solved, false otherwise.
   */
  bool getIsSolved() override;

  /**
   * @brief Prints the text of a puzzle.
   * @param index The position of the riddle in the list of riddles.
   */
  void displayRiddle(int index);

  /**
   * @brief Fills in the list of riddles and their answers.
   */
  void setRiddleQuestions();
};
#endif

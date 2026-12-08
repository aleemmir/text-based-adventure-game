/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#ifndef SCRAMBLEPUZZLE_HPP
#define SCRAMBLEPUZZLE_HPP

#include <memory>
#include <string>
#include <vector>

#include "ItemBase.hpp"
#include "PuzzleBase.hpp"
#include "UserInput.hpp"

/**
 * @brief A word puzzle where the player unscrambles a word.
 *
 * When the puzzle is created it selects the scrambled word at the given index
 * from a built-in list. The player is shown the scrambled letters and a clue, and
 * must type the original word. A wrong answer uses up one attempt.
 *
 * @see PuzzleBase
 * @see HealingRoom
 */
class ScramblePuzzle : public PuzzleBase {
 public:
  /**
   * @brief Constructs a ScramblePuzzle with the default number of attempts
   * and the scrambled word at the given index.
   * @param scrambleIndex The index of the question to be asked.
   */
  ScramblePuzzle(int scrambleIndex);

  bool getIsSolved() override;

  /**
   * @brief Asks the player for an answer and checks it.
   *
   * If the puzzle is already solved, prints a message and returns. Otherwise
   * the player i prompted for an answer. A correct answer marks the puzzle
   * as solved. A wrong asnwer uses up one attempt, and when no attempts are
   * left the correct answer is printed. The answer is compared exactly, so it
   * must be lowercase.
   *
   * @param userInput Used to read the player's answer.
   */
  void interact(Player* player, const UserInput& userInput) override;

  /**
   * @brief Prints the puzzle title, the clue, the scrambled word and the
   * number of attempts remaining.
   */
  void displayInstructions() override;

 private:
  /**
   * @brief One scrambled word along with its answer and clue.
   */
  struct Scrambled {
    std::string scrambledWord;
    std::string correctAnswer;
    std::string clue;
  };

  /// @brief Every scrambled word that the puzzle can chose from.
  std::vector<Scrambled> scrambles;

  /// @brief The scrambled word chosen for this puzzle.
  Scrambled currentScramble;

  /// @brief Input reader.
  std::unique_ptr<UserInput> userInput;

  /// @brief The scramble puzzle index
  int scrambleIndex;
};

#endif

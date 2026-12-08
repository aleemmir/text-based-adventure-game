/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#ifndef PUZZLEBASE_HPP
#define PUZZLEBASE_HPP

#include "Player.hpp"
#include "UserInput.hpp"

/**
 * @brief Abstract base class for all puzzles in the game.
 *
 * PuzzleBase tracks whether a puzzle has been solved and how many attempts
 * the player has.
 *
 * @see RiddlePuzzle
 */
class PuzzleBase {
 private:
  /// @brief Whether the puzzle has been solved.
  bool isSolved_ = false;

 protected:
  /// @brief The number of attempts associated with this puzzle.
  int attempts;
  bool failed;
  int maxAttempts = 2;

 public:
  /**
   * @brief Constructs an unsolved puzzle with a default number of attempts.
   */
  PuzzleBase();

  /**
   * @brief returns the failed boolean
   */
  bool getFailed();

  /**
   * @brief Updates failed boolean to the new result
   * @param hasFailed The state of whether the puzzle is solved
   */
  void setFailed(bool hasFailed);

  /**
   * @brief Resets the puzzle so it can be attempted again.
   */
  void resetAttempts();

  /**
   * @brief Removes one heart from the player
   * @param player The pointer to the player
   */
  void takeOneHeart(Player* player);


  /**
   * @brief Constructs an unsolved puzzle with a given number of attempts.
   * @param attempts The number of attempts for this puzzle.
   */
  explicit PuzzleBase(int attempts);

  /**
   * @brief Virtual destructor so derived puzzles are cleaned up correctly.
   */
  virtual ~PuzzleBase() = default;

  /**
   * @brief Sets whether the puzzle has been solved.
   * @param isSolved true to mark the puzzle sovled, false otherwise.
   */
  void setIsSolved(bool isSolved);

  /**
   * @brief Prints the instructions for the puzzle.
   */
  virtual void displayInstructions();

  /**
   * @brief Reports whether the puzzle has been solved.
   * @return true if the puzzle is solved, false otherwise.
   */
  virtual bool getIsSolved() = 0;

  /**
   * @brief Handles the player's input for this puzzle.
   * @param The pointer to the player
   * @param userInput The input entered by the player.
   */
  virtual void interact(Player* player, const UserInput& userInput) = 0;
};

#endif

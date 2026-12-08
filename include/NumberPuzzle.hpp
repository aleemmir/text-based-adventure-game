/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#ifndef NUMBERPUZZLE_HPP
#define NUMBERPUZZLE_HPP

#include <string>

#include "Player.hpp"
#include "PuzzleBase.hpp"

/**
 * @brief A puzzle where the player guesses a secret number from 1 to 10.
 * @see PuzzleBase
 */
class NumberPuzzle : public PuzzleBase {
 public:
  static const int kMin = 1;
  static const int kMax = 10;

  /**
   * @brief Constructs a numberPuzzle with the default number of attempts
   * and a random secret number between kMin and kMax
   */
  NumberPuzzle();

  /**
   * @brief Constructs a NumberPuzzle with a chosen secret number.
   * @param secretNumber The unumber the player must guess.
   */
  explicit NumberPuzzle(int secretNumber);

  void killPlayer(Player* player);

  /**
   * @brief Reports whether the puzzle has been solved.
   * @return true if the playe has guesses the secret number, false otherwise.
   */
  bool getIsSolved() override;

  /**
   * @brief Asks the player for guesses and checks them.
   * @param userInput Used to read the players guesses.
   */
  void interact(Player* player, const UserInput& userInput) override;

  /**
   * @brief Prints the puzzle title, the range of the secret number and the
   * number of attempts remaining.
   */
  void displayInstructions() override;

 private:
  /// @brief The secret number the user has to guess
  int secretNumber;
  /// @brief How many guesses the user is allowed
  int guessAttempts = 4;

  /**
   * @brief Converts the players text into a guess.
   * @param text The text the player entered
   * @param guess Set to the guess if the text is valid. Left unchanged
   * otherwise.
   * @return true if the text is a whole number from kMin to kMax, false
   * otherwise.
   */
  static bool parseGuess(const std::string& text, int* guess);
};

#endif

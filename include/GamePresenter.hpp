/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#ifndef GAMEPRESENTER_H_HPP
#define GAMEPRESENTER_H_HPP

/**
 * @brief Displays the games messages and menus to the player.
 * @see GameController
 */
class GamePresenter {
 private:
  bool displayedPrinthasSufficientInventorySize = false;
  int puzzleChoiceCount = 2;

 public:
 /**
  * @brief Prints the message shown when the player first appears in the game.
  */
  void displaySpawned();

  /**
   * @brief Prints the instructions shown when the player first appears in
   * the game.
   */
  void displaySpawnInstructions();

  /**
   * @brief Prints the list of actions the player can choose from on their
   * turn.
   */
  void printCommandChoices();

  /**
   * @brief Prints the choice offered to the player about attempting a puzzle.
   */
  void printPuzzleChoice();

  /**
   * @brief Prints the prompt that asks the player to enter their input.
   */
  void printPromtUserForInput();

  /**
   * @brief Prints the message shown when the player dies.
   */
  void printPlayerDied();

  /**
   * @brief Prints the message shown when the game is over.
   */
  void printGameOver();

  /**
   * @brief Printss the message shown when the player tries to attempt the 
   * end puzzle before they are allowed to.
   */
  void printNotAllowedToAttemptEndPuzzle();

  /**
   * @brief Prints the message saying the player has enough inventory space.
   */
  void printhasSufficientInventorySize();

  /**
   * @brief Prints the help text explaining how to play.
   */
  void printHelp();
  int getPuzzleChoiceCount();

  /**
   * @brief Makes the terminal look cleared by clearing the screen and moving
   * the cursor back to the top left
   */
  void clearScreen();
};

#endif

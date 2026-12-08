/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#ifndef USERINPUT_H_HPP
#define USERINPUT_H_HPP

#include <string>

/**
 * @brief Reads and checks the players input from the terminal.
 * @see GameController
 */
class UserInput {
 public:
  /**
   * @brief Wait for user input before next line otherwise cleared
   */
  void waitForInput() const;

  /**
   * @brief Reads a number from the player and checks that is is a valid
   * choice.
   * @param count The number of choices available.
   * @return The players choice.
   */
  int validateInput(int count) const;

  /**
   * @brief Prints a prompt and reads a line of text from the player.
   * @param prompt Pointer to the prompt to show.
   * @param value Pointer to the string that receives the players text.
   * @return true if the text was read successfully, false otherwise.
   */
  bool readStringInput(const std::string* prompt, std::string* value) const;
};
#endif

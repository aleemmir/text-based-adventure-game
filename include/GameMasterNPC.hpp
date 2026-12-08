/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#ifndef GAMEMASTER_HPP
#define GAMEMASTER_HPP

#include <memory>
#include <string>

#include "ItemBase.hpp"
#include "NPCBase.hpp"
#include "Player.hpp"

/**
 * @brief The character that runs the trivia challenge.
 * @see NPCBase
 * @see ItemBase
 * @see TriviaRoom
 */
class GameMasterNPC : public NPCBase {
 private:
  std::string hint;
  std::unique_ptr<ItemBase> item;

 public:
 /**
  * @brief Constructs a GameMasterNPC.
  * @param name The name of the game master.
  * @param hearts The number of hearts the game master has.
  */
  GameMasterNPC(std::string name, int hearts) : NPCBase(name, hearts) {}

  /**
   * @brief Prints the game masters dialogue.
   */
  void speak() override;
};
#endif

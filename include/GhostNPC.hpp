/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#ifndef GHOSTNPC_HPP
#define GHOSTNPC_HPP

#include <memory>
#include <string>

#include "ItemBase.hpp"
#include "NPCBase.hpp"
#include "Player.hpp"

/**
 * @brief A ghost NPC that the player can meet.
 * @see NPCBase
 * @see Player
 */
class GhostNPC : public NPCBase {
 private:
  std::unique_ptr<ItemBase> item;
  bool killer = false;

 public:
  /**
   * @brief Constructs a ghost NPC with a given name and number of hearts.
   * @param name The name of the ghost NPC.
   * @param hearts The number of hearts the ghost NPC has.
   */
  GhostNPC(std::string name, int hearts);

  /**
   * @brief Makes the ghost NPC speak to the player.
   */
  void speak() override;

  /**
   * @brief Kills the player if this is the killer ghost
   * @param player The player who accepted the puzzle.
   */
  void onPuzzleAccepted(Player* player) override;

  /**
   * @brief Gives the player an item if the ghost NPC has one.
   * @param player The player to give the item to.
   */

  /**
   * @brief Kills the player by setting their hearts to 0.
   * @param player The player to be killed.
   */
  void kill(Player* player);

  void setKiller(bool killer);
  bool getKiller();
};

#endif

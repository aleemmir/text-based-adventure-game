/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#ifndef HEALERNPC_HPP
#define HEALERNPC_HPP

#include <memory>
#include <string>

#include "ItemBase.hpp"
#include "NPCBase.hpp"
#include "Player.hpp"

/**
 * @brief A friendly NPC that restores a player's hearts.
 *
 * The HealerNPC lives in the HealingRoom. It offeres to restore one heart to
 * the player once the player has solved the room's puzzle.
 *
 * @see NPCBase
 * @see HealingRoom
 */
class HealerNPC : public NPCBase {
 private:
  std::string hint;
  std::unique_ptr<ItemBase> item;

 public:
  HealerNPC() : NPCBase("Healer", 1) {}
  /**
   * @brief Constructs a HealerNPC
   * @param name The name of the healer.
   * @param hearts The number of hearts the healer has.
   */
  HealerNPC(std::string name, int hearts);

  /**
   * @bri : NPCBase(name, hearts) {}ef Prints the healer's greeting, which tells
   * the player that solving the puzzle will restore 1 heart.
   */
  void speak() override;
};
#endif

/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#ifndef NPCBASE_HPP
#define NPCBASE_HPP

#include <memory>
#include <string>

#include "ItemBase.hpp"

class Player;

/**
 * @class NPCBase NPCBase.hpp "NPCBase.hpp"
 * @brief The base class for other NPCs to inherit from
 */
class NPCBase {
 public:
  NPCBase(std::string name, int hearts) : name_(name), hearts_(hearts) {}
  virtual ~NPCBase() = default;

  std::string getName();
  int getHearts();
  void display();

  void setItem(std::unique_ptr<ItemBase> item);

  virtual void speak() = 0;
  virtual void giveItem(Player* player);

  /**
   * @brief Called when the player agrees to try this NPC's puzzle. Does nothing
   * by default. Derived NPCs can override it to act on the player before the
   * puzzle starts.
   */
  virtual void onPuzzleAccepted(Player*) {}

 private:
  std::string name_;
  int hearts_;
  std::unique_ptr<ItemBase> item;
};

#endif

/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#ifndef SYRINGEITEM_HPP
#define SYRINGEITEM_HPP

#include <string>

#include "ItemBase.hpp"

class Player;

/**
 * @brief An item that is a syringe filled with mud.
 *
 * @see ItemBase
 * @see Healing ROom
 */
class SyringeItem : public ItemBase {
 public:
  /**
   * @brief Constructs a SyringeItem.
   */
  SyringeItem(std::string name, std::string description);

  /**
   * @brief Prints that the item is a syringe filled with mud, and how many
   * millimeters of mud it contains.
   */
  void display() const override;

  /**
   * @brief Prints that the player used the syringe.
   */
  void action() override;

  void playerAction(Player* player) override;

  /**
   * @brief Restores 1 heart to the given player and prints a message.
   *
   * If @p player is null, prints "No player to heal" and changes nothing.
   *
   * @param player Pointer to the player to heal. Not owned by the Syringe.
   */
  bool useSyringe(Player* player);

 private:
  bool usedSyringe = false;
  /// @brief The amount of mud in the syringe, in milliliters.
  double MillilitersOfMud;
};

#endif

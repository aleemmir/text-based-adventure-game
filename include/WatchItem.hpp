/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#ifndef WATCHITEM_HPP
#define WATCHITEM_HPP

#include <string>

#include "ItemBase.hpp"

/**
 * @brief An watch item that the player can find and use.
 *
 * Stores its name and description through ItemBase and only overrides
 * how the item is used and displayed.
 *
 * @see ItemBase
 */
class WatchItem : public ItemBase {
 public:
  /**
   * @brief Constructs a WatchItem
   * @param name The name of the watch
   * @param description A description of the watch shown to the player.
   */
  WatchItem(std::string name, std::string description)
      : ItemBase(name, description) {}

  /**
   * @brief Performs the watch's action when the player used it.
   */
  void action() override;
};
#endif

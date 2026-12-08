/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#ifndef INVENTORY_HPP
#define INVENTORY_HPP

#include <vector>
#include <memory>

#include "ItemBase.hpp"

/**
 * @brief A collection of items carried by a player.
 * 
 * The Inventory owns every item added to it through std::unique_ptr. Items
 * are kept in the order that they were added.
 * 
 * @see ItemBase
 * @see Player
 */
class Inventory {
 public:
  /// @brief Constructs an empty Inventory.
  Inventory() = default;

  /// @brief Destroys an empty Inventory along with every item it owns.
  ~Inventory() = default;

  /**
   * @brief Adds an item to the end of the inventory.
   * 
   * A null pointer is ignored.
   * 
   * @param item The item to add. Ownership moves to the inventory.
   */
  void addItem(std::unique_ptr<ItemBase> item);

  /**
   * @brief Removes and destroys an item from the inventory.
   * 
   * The item is found by ites address, so @p item must be an object that is
   * stored in this inventory. Prints "Item removed from inventory" on
   * success, or "Item not found" if it is not in the inventory.
   * 
   * @param item The item to remove.
   */
  void removeItem(const ItemBase& item);

  /**
   * @brief Prints every item in the inventory.
   * 
   * Prints "Inventory is empty" if there are no items. Otherwise prints a
   * header followed by the output of ItemBase::display() for each item.
   */
  void displayInventory();

  /**
   * @brief Gets read only access to the items.
   * @return A const reference to the vector of owned items.
   */
  const std::vector<std::unique_ptr<ItemBase>>& getItems() const;

 private:
  /// @brief The items owned by this inventory, in the order they were added.
  std::vector<std::unique_ptr<ItemBase>> items;
};

#endif

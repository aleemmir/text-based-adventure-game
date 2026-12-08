/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#ifndef ITEMBASE_HPP
#define ITEMBASE_HPP

#include <string>

// forward declaration of player
class Player;

/**
 * @class ItemBase ItemBase.hpp "ItemBase.hpp"
 * @brief The base class for other Items to inherit from
 */
class ItemBase {
 public:
  /**
   * @brief Displays the item by printing it.
   */
  virtual void display() const;

  /**
   * @brief Prints the action of the specific item.
   */
  virtual void action() = 0;

  virtual void playerAction(Player* player);

  std::string getName() const;
  std::string getDescription() const;

  ItemBase(std::string name, std::string description)
      : name_(name), description_(description) {}
  virtual ~ItemBase() = default;

 private:
  std::string name_;
  std::string description_;
};

#endif

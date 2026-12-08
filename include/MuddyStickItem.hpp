/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#ifndef MUDDYSTICKITEM_HPP
#define MUDDYSTICKITEM_HPP

#include <string>

#include "ItemBase.hpp"

/**
 * @class MuddyStickItem MuddyStickItem.hpp "MuddyStickItem.hpp"
 * @brief An item in the game that is collected
 */
class MuddyStickItem : public ItemBase {
 public:
  MuddyStickItem(std::string name, std::string description,
                 std::string viscovityOfMud, int stickLengthMm)
      : ItemBase(name, description),
        viscovityOfMud_(viscovityOfMud),
        stickLengthMm_(stickLengthMm) {}
  virtual ~MuddyStickItem() = default;

  void display() const override;
  void action() override;

 private:
  std::string viscovityOfMud_;
  int stickLengthMm_;
};

#endif

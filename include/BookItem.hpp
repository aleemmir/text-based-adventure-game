/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#ifndef BOOKItem_HPP
#define BOOKItem_HPP

#include <string>

#include "ItemBase.hpp"

/**
 * @brief An item representing a book that the player can find and read.
 * @see ItemBase
 */
class BookItem : public ItemBase {
 public:
 /**
  * @brief Constructs a BookItem with the given name and description.
  * @param name The name of the book item.
  * @param description A brief description of the book item.
  */
  BookItem(std::string name, std::string description);
  virtual ~BookItem() = default;

  /**
   * @brief Performs the books action when the player uses it.
   */
  void action() override;

  /**
   * @brief Sets the content lore of the book item.
   */
  void setContentLore();

 protected:
  std::string contentLore;
};

#endif

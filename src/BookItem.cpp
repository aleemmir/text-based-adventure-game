/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#include "BookItem.hpp"

#include <iostream>

BookItem::BookItem(std::string name, std::string description)
    : ItemBase(name, description) {
  setContentLore();
}

void BookItem::action() { std::cout << contentLore << std::endl; }

void BookItem::setContentLore() {
  contentLore =
      "You don't have to see the whole staircase "
      "just take the first step.\n"
      "— Martin Luther King Jr.";
}

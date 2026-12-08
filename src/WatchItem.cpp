/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#include "WatchItem.hpp"

#include <ctime>
#include <iostream>

void WatchItem::action() {
  std::time_t now = std::time(nullptr);
  std::cout << "Current time: " << std::ctime(&now);
}

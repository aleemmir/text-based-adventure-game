/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#include "MuddyStickItem.hpp"

#include <iostream>

using std::cout;

void MuddyStickItem::display() const {
  cout << "Name: " << getName() << " ~ " << getDescription() << " "
       << "Viscovity of Mud: " << viscovityOfMud_ << ", "
       << "Stick Length in mm: " << stickLengthMm_ << ".\n";
}

void MuddyStickItem::action() {
  std::cout << "You bravely swing the " << getName()
            << " around spraying mud everywhere" << "\n";
}

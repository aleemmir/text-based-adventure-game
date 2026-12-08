/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#include "UserInput.hpp"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>
#include <string>

void UserInput::waitForInput() const {
  std::cout << "Press return to continue...";
  std::string line;
  std::getline(std::cin, line);
}

int UserInput::validateInput(int count) const {
  int num = 0;

  do {
    if (!(std::cin >> num)) {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << "Invalid input. Please enter a valid number.\n";
      num = 0;
      continue;
    }

    if (std::cin.peek() != std::char_traits<char>::eof()) {
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    if (num < 1 || num > count) {
      std::cout << "Invalid input. Numbers " << count + 1
                << " or greater (or less than 1) are not allowed.\n";
    }
  } while (num < 1 || num > count);

  return num;
}

bool UserInput::readStringInput(const std::string* prompt,
                                std::string* value) const {
  std::cout << *prompt;

  if (!std::getline(std::cin, *value)) {
    if (std::cin.eof()) {
      std::cerr << "\nInput ended before a value was read.\n";
    } else {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cerr << "Unable to read input.\n";
    }
    return false;
  }

  if (value->empty()) {
    std::cerr << "Input cannot be empty.\n";
    return false;
  }

  std::transform(
      value->begin(), value->end(), value->begin(),
      [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

  return true;
}

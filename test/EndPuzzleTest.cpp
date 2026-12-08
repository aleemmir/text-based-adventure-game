#include <gtest/gtest.h>

#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "EndPuzzle.hpp"

class TestItem : public ItemBase {
 public:
  explicit TestItem(const std::string& name) : ItemBase(name, "") {}

  void display() const override {}
  void action() override {}
};

std::vector<std::unique_ptr<ItemBase>> makeItems(int count) {
  std::vector<std::unique_ptr<ItemBase>> items;
  for (int i = 0; i < count; ++i)
    items.push_back(std::make_unique<TestItem>("item"));
  return items;
}

void swapItems(EndPuzzle& puzzle  // NOLINT(runtime/references)
               ,
               int first, int second, int itemCount) {
  std::istringstream input(std::to_string(first) + "\n" +
                           std::to_string(second) + "\n");
  std::streambuf* originalInput = std::cin.rdbuf(input.rdbuf());
  UserInput userInput;
  puzzle.askAndSwap(userInput, itemCount);
  std::cin.rdbuf(originalInput);
}

TEST(EndPuzzleTest, RejectsEmptyPuzzle) {
  EXPECT_THROW(EndPuzzle(makeItems(0)), std::invalid_argument);
}

TEST(EndPuzzleTest, RejectsSingleItemPuzzle) {
  EXPECT_THROW(EndPuzzle(makeItems(1)), std::invalid_argument);
}

TEST(EndPuzzleTest, CountsCorrectItemsInPartialArrangement) {
  EndPuzzle puzzle(makeItems(3));

  if (puzzle.numberCorrect() != 1) {
    const int swaps[][2] = {{1, 2}, {1, 3}, {2, 3}};
    for (const auto& swap : swaps) {
      swapItems(puzzle, swap[0], swap[1], 3);
      if (puzzle.numberCorrect() == 1) break;
      swapItems(puzzle, swap[0], swap[1], 3);
    }
  }

  EXPECT_EQ(puzzle.numberCorrect(), 1);
  EXPECT_FALSE(puzzle.getIsSolved());
}

TEST(EndPuzzleTest, SolvedPuzzleHasEveryItemCorrect) {
  EndPuzzle puzzle(makeItems(2));
  std::istringstream input("1\n1\n2\n\n");
  std::streambuf* originalInput = std::cin.rdbuf(input.rdbuf());
  UserInput userInput;
  Player player(3);
  puzzle.interact(&player, userInput);
  std::cin.rdbuf(originalInput);

  EXPECT_EQ(puzzle.numberCorrect(), 2);
  EXPECT_TRUE(puzzle.getIsSolved());
}

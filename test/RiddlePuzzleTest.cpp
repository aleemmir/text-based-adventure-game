#include <gtest/gtest.h>

#include <iostream>
#include <sstream>
#include <string>

#include "Player.hpp"
#include "RiddlePuzzle.hpp"

namespace {
void answer(RiddlePuzzle* puzzle, const std::string& input,
            Player* player = nullptr) {
  std::istringstream inputStream(input);
  std::streambuf* originalInput = std::cin.rdbuf(inputStream.rdbuf());
  UserInput userInput;
  Player defaultPlayer(3);
  if (!player) {
    player = &defaultPlayer;
  }
  puzzle->interact(player, userInput);
  std::cin.rdbuf(originalInput);
}
}  // namespace

TEST(RiddlePuzzleTest, AllowsCorrectAnswerAfterOneIncorrectAttempt) {
  RiddlePuzzle puzzle(0);

  answer(&puzzle, "wrong\n");
  EXPECT_FALSE(puzzle.getFailed());
  EXPECT_FALSE(puzzle.getIsSolved());

  answer(&puzzle, "keyboard\n");
  EXPECT_FALSE(puzzle.getFailed());
  EXPECT_TRUE(puzzle.getIsSolved());
}

TEST(RiddlePuzzleTest, FailsAfterTwoIncorrectAttempts) {
  RiddlePuzzle puzzle(0);
  Player player(3);

  answer(&puzzle, "wrong\n", &player);
  EXPECT_FALSE(puzzle.getFailed());

  answer(&puzzle, "still wrong\n", &player);
  EXPECT_TRUE(puzzle.getFailed());
  EXPECT_FALSE(puzzle.getIsSolved());
  EXPECT_EQ(player.getHearts(), 2);

  answer(&puzzle, "keyboard\n");
  EXPECT_FALSE(puzzle.getFailed());
  EXPECT_TRUE(puzzle.getIsSolved());
}

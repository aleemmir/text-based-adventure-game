#include <gtest/gtest.h>

#include <iostream>
#include <sstream>
#include <string>

#include "NumberPuzzle.hpp"
#include "Player.hpp"

namespace {
class InputScope {
 public:
  explicit InputScope(const std::string& input)
      : input_(input), original_(std::cin.rdbuf(input_.rdbuf())) {}
  ~InputScope() { std::cin.rdbuf(original_); }

 private:
  std::istringstream input_;
  std::streambuf* original_;
};

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

std::string play(NumberPuzzle* puzzle, const std::string& input,
                 Player* player = nullptr) {
  InputScope inputScope(input);
  UserInput userInput;
  Player defaultPlayer(3);
  if (!player) {
    player = &defaultPlayer;
  }
  testing::internal::CaptureStdout();
  testing::internal::CaptureStderr();
  puzzle->interact(player, userInput);
  testing::internal::GetCapturedStderr();
  return testing::internal::GetCapturedStdout();
}
}  // namespace

TEST(NumberPuzzleTest, FixedConstructorStartsUnsolved) {
  NumberPuzzle puzzle(7);

  EXPECT_FALSE(puzzle.getIsSolved());
  EXPECT_FALSE(puzzle.getFailed());
}

TEST(NumberPuzzleTest, DefaultConstructorCreatesPlayablePuzzle) {
  NumberPuzzle puzzle;

  EXPECT_FALSE(puzzle.getIsSolved());
  EXPECT_FALSE(puzzle.getFailed());
}

TEST(NumberPuzzleTest, DisplayInstructionsShowsRangeAndAttempts) {
  NumberPuzzle puzzle(7);

  testing::internal::CaptureStdout();
  puzzle.displayInstructions();
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_TRUE(contains(output, "Number Puzzle"));
  EXPECT_TRUE(contains(output, "I'm thinking of a number"));
  EXPECT_TRUE(contains(output, "from 1 to 10"));
  EXPECT_TRUE(contains(output, "Attempts remaining: 4"));
}

TEST(NumberPuzzleTest, CorrectGuessSolvesPuzzle) {
  NumberPuzzle puzzle(7);
  const std::string output = play(&puzzle, "7\n");

  EXPECT_TRUE(puzzle.getIsSolved());
  EXPECT_FALSE(puzzle.getFailed());
  EXPECT_TRUE(contains(output, "Correct! You solved the puzzle."));
}

TEST(NumberPuzzleTest, GuessBelowSecretIsReportedTooLow) {
  NumberPuzzle puzzle(7);
  const std::string output = play(&puzzle, "3\n7\n");

  EXPECT_TRUE(puzzle.getIsSolved());
  EXPECT_TRUE(contains(output, "Too low."));
  EXPECT_TRUE(contains(output, "Attempts remaining: 3"));
}

TEST(NumberPuzzleTest, GuessAboveSecretIsReportedTooHigh) {
  NumberPuzzle puzzle(4);
  const std::string output = play(&puzzle, "9\n4\n");

  EXPECT_TRUE(puzzle.getIsSolved());
  EXPECT_TRUE(contains(output, "Too high."));
  EXPECT_TRUE(contains(output, "Attempts remaining: 3"));
}

TEST(NumberPuzzleTest, InvalidGuessDoesNotImmediatelyEndPuzzle) {
  NumberPuzzle puzzle(5);
  const std::string output = play(&puzzle, "not-a-number\n5\n");

  EXPECT_TRUE(puzzle.getIsSolved());
  EXPECT_TRUE(contains(output,
                        "Please enter a whole number from 1 to 10."));
}

TEST(NumberPuzzleTest, FourIncorrectGuessesExhaustAttempts) {
  NumberPuzzle puzzle(7);
  Player player(3);
  const std::string output = play(&puzzle, "1\n10\n2\n3\n", &player);

  EXPECT_FALSE(puzzle.getIsSolved());
  EXPECT_TRUE(puzzle.getFailed());
  EXPECT_EQ(player.getHearts(), 0);
  EXPECT_FALSE(player.getIsAlive());
  EXPECT_TRUE(contains(output, "You ran out of attempts!"));
  EXPECT_TRUE(contains(output, "The number was 7."));
}

TEST(NumberPuzzleTest, SolvedPuzzleRejectsFurtherInteraction) {
  NumberPuzzle puzzle(7);
  play(&puzzle, "7\n");
  const std::string output = play(&puzzle, "1\n");

  EXPECT_TRUE(puzzle.getIsSolved());
  EXPECT_TRUE(contains(output,
                        "This puzzle has already been solved!"));
}

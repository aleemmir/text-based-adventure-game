#include <gtest/gtest.h>

#include <sstream>
#include <string>

#include "Player.hpp"
#include "TriviaPuzzle.hpp"

namespace {
bool has(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

std::string answer(TriviaPuzzle* puzzle, const std::string& input,
                   Player* player = nullptr) {
  std::istringstream stream(input);
  std::streambuf* original = std::cin.rdbuf(stream.rdbuf());
  UserInput userInput;
  Player defaultPlayer(3);
  if (!player) {
    player = &defaultPlayer;
  }

  testing::internal::CaptureStdout();
  puzzle->interact(player, userInput);
  const std::string output = testing::internal::GetCapturedStdout();
  std::cin.rdbuf(original);
  return output;
}
}  // namespace

TEST(TriviaPuzzleTest, DisplaysInstructionsAndQuestion) {
  TriviaPuzzle puzzle(0);

  testing::internal::CaptureStdout();
  puzzle.displayInstructions();
  puzzle.displayQuestion(0);
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_TRUE(has(output, "Trivia Puzzle"));
  EXPECT_TRUE(has(output, "largest ocean"));
  EXPECT_TRUE(has(output, "Pacific"));
  EXPECT_TRUE(has(output, "Attempts remaining: 2"));
}

TEST(TriviaPuzzleTest, CorrectAnswerSolvesPuzzle) {
  TriviaPuzzle puzzle(0);
  const std::string output = answer(&puzzle, "4\n");

  EXPECT_TRUE(puzzle.getIsSolved());
  EXPECT_FALSE(puzzle.getFailed());
  EXPECT_TRUE(has(output, "Correct"));
}

TEST(TriviaPuzzleTest, WrongAnswerThenCorrectAnswerSolvesPuzzle) {
  TriviaPuzzle puzzle(1);
  const std::string output = answer(&puzzle, "2\n1\n");

  EXPECT_TRUE(puzzle.getIsSolved());
  EXPECT_TRUE(has(output, "Incorrect"));
  EXPECT_TRUE(has(output, "Correct"));
}

TEST(TriviaPuzzleTest, TwoWrongAnswersFailPuzzle) {
  TriviaPuzzle puzzle(2);
  Player player(3);
  const std::string output = answer(&puzzle, "1\n2\n", &player);

  EXPECT_FALSE(puzzle.getIsSolved());
  EXPECT_TRUE(puzzle.getFailed());
  EXPECT_EQ(player.getHearts(), 2);
  EXPECT_TRUE(has(output, "ran out of attempts"));
}

TEST(TriviaPuzzleTest, FailedPuzzleCanBeRetriedWithResetAttempts) {
  TriviaPuzzle puzzle(0);
  Player player(3);

  const std::string failedOutput = answer(&puzzle, "1\n2\n", &player);
  EXPECT_TRUE(puzzle.getFailed());
  EXPECT_TRUE(has(failedOutput, "ran out of attempts"));

  const std::string retryOutput = answer(&puzzle, "4\n", &player);
  EXPECT_FALSE(puzzle.getFailed());
  EXPECT_TRUE(puzzle.getIsSolved());
  EXPECT_TRUE(has(retryOutput, "Attempts reset."));
  EXPECT_TRUE(has(retryOutput, "Correct"));
}

TEST(TriviaPuzzleTest, SolvedPuzzleRejectsFurtherInteraction) {
  TriviaPuzzle puzzle(0);
  answer(&puzzle, "4\n");
  const std::string output = answer(&puzzle, "1\n");

  EXPECT_TRUE(puzzle.getIsSolved());
  EXPECT_TRUE(has(output, "already been solved"));
}

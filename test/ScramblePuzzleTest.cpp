#include <gtest/gtest.h>

#include <algorithm>
#include <cctype>
#include <iostream>
#include <map>
#include <sstream>
#include <string>

#include "Player.hpp"
#include "ScramblePuzzle.hpp"

namespace {
bool has(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

std::string shown(ScramblePuzzle* p) {
  testing::internal::CaptureStdout();
  p->displayInstructions();
  return testing::internal::GetCapturedStdout();
}

std::string answerFor(ScramblePuzzle* p) {
  static const std::map<std::string, std::string> answers = {
      {"EHRICURAN", "hurricane"},
      {"UTHOSEGIL", "lighthouse"},
      {"VYISTUINER", "university"},
      {"PARIAENL", "airplane"},
      {"ITUGRA", "guitar"}};
  std::string out = shown(p);
  for (const auto& e : answers) {
    if (has(out, e.first)) {
      return e.second;
    }
  }
  return "";
}

std::string play(ScramblePuzzle* p, const std::string& typed,
                 Player* player = nullptr) {
  std::istringstream in(typed);
  std::streambuf* old = std::cin.rdbuf(in.rdbuf());
  UserInput userInput;
  Player defaultPlayer(3);
  if (!player) {
    player = &defaultPlayer;
  }
  testing::internal::CaptureStdout();
  testing::internal::CaptureStderr();
  p->interact(player, userInput);
  testing::internal::GetCapturedStderr();
  std::string out = testing::internal::GetCapturedStdout();
  std::cin.rdbuf(old);
  return out;
}
}  // namespace

TEST(ScramblePuzzleTest, StartsUnsolvedAndShowsInstructions) {
  ScramblePuzzle puzzle(0);
  std::string out = shown(&puzzle);

  EXPECT_FALSE(puzzle.getIsSolved());
  EXPECT_TRUE(has(out, "Clue: "));
  EXPECT_TRUE(has(out, "Scrambled word: "));
  EXPECT_TRUE(has(out, "Attempts remaining: 2"));
  EXPECT_FALSE(answerFor(&puzzle).empty());
}

TEST(ScramblePuzzleTest, SelectsScrambleUsingConstructorIndex) {
  ScramblePuzzle puzzle(2);
  const std::string output = shown(&puzzle);

  EXPECT_TRUE(has(output, "VYISTUINER"));
  EXPECT_TRUE(has(output, "Place for higher education"));
}

TEST(ScramblePuzzleTest, SolvesPuzzleWithCorrectAnswer) {
  ScramblePuzzle puzzle(0);
  std::string answer = answerFor(&puzzle);
  std::string out = play(&puzzle, answer);

  EXPECT_TRUE(puzzle.getIsSolved());
  EXPECT_TRUE(has(out, "Correct! You solved the puzzle."));
}

TEST(ScramblePuzzleTest, DoesNotSolvePuzzleWithIncorrectAnswer) {
  ScramblePuzzle puzzle(0);
  std::string out = play(&puzzle, "wrong answer");

  EXPECT_FALSE(puzzle.getIsSolved());
  EXPECT_TRUE(has(out, "Incorrect"));
  EXPECT_TRUE(has(out, "Attempts remaining: 1"));
}

TEST(ScramblePuzzleTest, DoesNotAllowInteractionAfterSolved) {
  ScramblePuzzle puzzle(0);
  std::string answer = answerFor(&puzzle);
  play(&puzzle, answer);
  std::string out = play(&puzzle, "wrong answer");

  EXPECT_TRUE(puzzle.getIsSolved());
  EXPECT_TRUE(has(out, "This puzzle has already been solved!"));
}

TEST(ScramblePuzzleTest, DoesNotAllowInteractionAfterAttemptsExhausted) {
  ScramblePuzzle puzzle(0);
  Player player(3);
  std::string out =
      play(&puzzle, "wrong answer\nanother wrong answer\n", &player);

  EXPECT_FALSE(puzzle.getIsSolved());
  EXPECT_TRUE(has(out, "Incorrect"));
  EXPECT_TRUE(puzzle.getFailed());
  EXPECT_EQ(player.getHearts(), 2);
  EXPECT_TRUE(has(out, "You ran out of attempts!"));

  const std::string afterAttemptsExhausted =
      play(&puzzle, "another wrong answer", &player);
  EXPECT_TRUE(has(afterAttemptsExhausted, "Attempts reset."));
  EXPECT_FALSE(puzzle.getFailed());
}

#include <gtest/gtest.h>

#include "TriviaRoom.hpp"

TEST(TriviaRoomTest, ConstructorStoresTitleAndDescription) {
  TriviaRoom room("Trivia Hall", "Answer every question");

  EXPECT_EQ(room.title(), "Trivia Hall");
  EXPECT_EQ(room.description(), "Answer every question");
}

TEST(TriviaRoomTest, AllPuzzlesSolvedReturnsTrue) {
  TriviaRoom room("Trivia Hall", "Answer every question");

  EXPECT_TRUE(room.allPuzzlesSolved());
}

TEST(TriviaRoomTest, NullPlayerDoesNotPrintTaunt) {
  TriviaRoom room("Trivia Hall", "Answer every question");

  testing::internal::CaptureStdout();
  room.onTurnPassed(nullptr);
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_TRUE(output.empty());
}

TEST(TriviaRoomTest, UnsolvedPuzzleWithNpcAndPlayerPrintsTaunt) {
  TriviaRoom room("Trivia Hall", "Answer every question");
  room.setNPC(std::make_unique<GameMasterNPC>("Quizmaster", 1));
  room.setPuzzle(std::make_unique<TriviaPuzzle>(0));
  Player player(3);

  testing::internal::CaptureStdout();
  room.onTurnPassed(&player);
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_FALSE(output.empty());
  EXPECT_TRUE(output.find("Quizmaster") != std::string::npos ||
              output.find("Trivia Hall") != std::string::npos);
}


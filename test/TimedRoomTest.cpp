#include <gtest/gtest.h>

#include <string>

#include "Player.hpp"
#include "TimedRoom.hpp"

TEST(TimedRoomTest, CountdownDoesNotDamageBeforeThirdTurn) {
  TimedRoom room("Timed room", "A test room.");
  Player player(3);

  for (int turn = 0; turn < 2; ++turn) {
    room.onTurnPassed(&player);
  }

  EXPECT_EQ(player.getHearts(), 3);
  EXPECT_EQ(room.getRemainingTurnsToDamage(), 1);
}

TEST(TimedRoomTest, ThirdTurnDamagesPlayerAndResetsCountdown) {
  TimedRoom room("Timed room", "A test room.");
  Player player(3);

  for (int turn = 0; turn < 3; ++turn) {
    room.onTurnPassed(&player);
  }

  EXPECT_EQ(player.getHearts(), 2);
  EXPECT_EQ(room.getRemainingTurnsToDamage(), 3);
}

TEST(TimedRoomTest, NullPlayerDoesNotAdvanceCountdown) {
  TimedRoom room("Timed room", "A test room.");

  room.onTurnPassed(nullptr);

  EXPECT_EQ(room.getRemainingTurnsToDamage(), 3);
}

TEST(TimedRoomTest, DeadPlayerDoesNotAdvanceCountdown) {
  TimedRoom room("Timed room", "A test room.");
  Player player(0);

  testing::internal::CaptureStdout();
  room.onTurnPassed(&player);
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_TRUE(output.empty());
  EXPECT_EQ(room.getRemainingTurnsToDamage(), 3);
  EXPECT_EQ(player.getHearts(), 0);
}

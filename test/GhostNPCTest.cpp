#include <gtest/gtest.h>

#include <string>

#include "GhostNPC.hpp"
#include "Player.hpp"

namespace {
bool has(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}
}  // namespace

TEST(GhostNPCTest, SpeaksDifferentlyForFriendlyAndKillerGhost) {
  GhostNPC ghost("Specter", 2);

  testing::internal::CaptureStdout();
  ghost.speak();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(has(output, "Welcome traveler"));

  ghost.setKiller(true);
  EXPECT_TRUE(ghost.getKiller());

  testing::internal::CaptureStdout();
  ghost.speak();
  output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(has(output, "Continue at your own peril"));
}

TEST(GhostNPCTest, KillerAcceptedPuzzleKillsPlayer) {
  GhostNPC ghost("Killer", 1);
  ghost.setKiller(true);
  Player player(3);

  testing::internal::CaptureStdout();
  ghost.onPuzzleAccepted(&player);
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_FALSE(player.getIsAlive());
  EXPECT_EQ(player.getHearts(), 0);
  EXPECT_TRUE(has(output, "killed by the killer ghost"));
}

TEST(GhostNPCTest, NullPlayerDoesNotCauseKill) {
  GhostNPC ghost("Killer", 1);
  ghost.setKiller(true);

  EXPECT_NO_THROW(ghost.onPuzzleAccepted(nullptr));
}

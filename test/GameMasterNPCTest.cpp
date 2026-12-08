#include <gtest/gtest.h>

#include <string>

#include "GameMasterNPC.hpp"

namespace {
bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}
}  // namespace

TEST(GameMasterNPCTest, ConstructorSetsNameAndHearts) {
  GameMasterNPC npc("Trivia Master", 4);

  EXPECT_EQ(npc.getName(), "Trivia Master");
  EXPECT_EQ(npc.getHearts(), 4);
}

TEST(GameMasterNPCTest, SpeakWelcomesPlayerToTriviaRoom) {
  GameMasterNPC npc("Trivia Master", 4);

  testing::internal::CaptureStdout();
  npc.speak();
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_TRUE(contains(output, "Welcome to the infamous trivia room! "));
  EXPECT_TRUE(contains(output, "Can you beat my puzzle?"));
}

TEST(GameMasterNPCTest, GiveItemWithoutItemReportsNoItem) {
  GameMasterNPC npc("Trivia Master", 4);
  Player player(3);

  testing::internal::CaptureStdout();
  npc.giveItem(&player);
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_TRUE(contains(output, "This NPC has no item to give."));
  EXPECT_TRUE(player.getInventory().getItems().empty());
}

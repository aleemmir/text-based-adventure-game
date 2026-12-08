#include <gtest/gtest.h>

#include <string>

#include "DumbNPC.hpp"

namespace {
bool has(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}
}  // namespace

TEST(DumbNPCTest, ConstructorSetsNameAndHearts) {
  DumbNPC npc("Dumb NPC", 3);

  EXPECT_EQ(npc.getName(), "Dumb NPC");
  EXPECT_EQ(npc.getHearts(), 3);
}

TEST(DumbNPCTest, SpeakOutputsOneVerse) {
  DumbNPC npc("Dumb NPC", 3);

  testing::internal::CaptureStdout();
  npc.speak();
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_GT(output.size(), 1);
  EXPECT_EQ(output.find('\n'), output.size() - 1);
}

TEST(DumbNPCTest, BabbleOutputsOneVerse) {
  DumbNPC npc("Dumb NPC", 3);

  testing::internal::CaptureStdout();
  npc.babble();
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_GT(output.size(), 1);
  EXPECT_EQ(output.find('\n'), output.size() - 1);
}

TEST(DumbNPCTest, SlapUsesNpcName) {
  DumbNPC npc("Caveman", 1);

  testing::internal::CaptureStdout();
  npc.slap();
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_TRUE(has(output, "Caveman has slapped themself tenderly."));
}

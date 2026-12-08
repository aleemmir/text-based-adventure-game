#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "DumbNPC.hpp"
#include "EndPuzzle.hpp"
#include "LobbyRoom.hpp"
#include "PuzzleBase.hpp"
#include "UserInput.hpp"

class LobbyTestItem : public ItemBase {
 public:
  LobbyTestItem() : ItemBase("test item", "") {}

  void display() const override {}
  void action() override {}
};

class TestPuzzle : public PuzzleBase {
 public:
  explicit TestPuzzle(bool solved) : solved_(solved) {}

  void displayInstructions() override {}
  bool getIsSolved() override { return solved_; }
  void interact(Player*, const UserInput&) override {}

 private:
  bool solved_;
};

std::unique_ptr<EndPuzzle> makeEndPuzzle() {
  std::vector<std::unique_ptr<ItemBase>> items;
  items.push_back(std::make_unique<LobbyTestItem>());
  items.push_back(std::make_unique<LobbyTestItem>());
  return std::make_unique<EndPuzzle>(std::move(items));
}

TEST(LobbyRoomTest, ExitPuzzleCompletedReflectsPuzzleSolvedState) {
  LobbyRoom room("Lobby", "A test lobby");

  EXPECT_TRUE(room.exitPuzzleCompleted(std::make_unique<TestPuzzle>(true)));
  EXPECT_FALSE(room.exitPuzzleCompleted(std::make_unique<TestPuzzle>(false)));
}

// NOTE: I may adjust the below tests depending on how accessing the NPC will
// work in the very near furture.

TEST(LobbyRoomTest, EndPuzzleSetterAndGetterRetainRoomOwnership) {
  LobbyRoom room("Lobby", "A test lobby");
  auto puzzle = makeEndPuzzle();
  PuzzleBase* puzzleView = puzzle.get();
  room.setPuzzle(std::move(puzzle));

  EXPECT_EQ(room.getPuzzle(), puzzleView);
  EXPECT_EQ(room.getPuzzle(), puzzleView);
}

TEST(LobbyRoomTest, DumbNPCSetterAndGetterRetainRoomOwnership) {
  LobbyRoom room("Lobby", "A test lobby");
  auto npc = std::make_unique<DumbNPC>("Dumb NPC", 3);
  NPCBase* npcView = npc.get();
  room.setNPC(std::move(npc));

  ASSERT_EQ(room.getNPC(), npcView);
  EXPECT_EQ(room.getNPC()->getName(), "Dumb NPC");
  EXPECT_EQ(room.getNPC(), npcView);
}

TEST(LobbyRoomTest, TurnPassedNullPlayerDoesNothing) {
  LobbyRoom room("Lobby", "A test lobby");

  EXPECT_NO_THROW(room.onTurnPassed(nullptr));
}

TEST(LobbyRoomTest, TurnPassedReportsItemsNeeded) {
  LobbyRoom room("Lobby", "A test lobby");
  Player player(3);

  testing::internal::CaptureStdout();
  room.onTurnPassed(&player);
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_NE(output.find("3 more items"), std::string::npos);
}

TEST(LobbyRoomTest, TurnPassedSilentWithEnoughItems) {
  LobbyRoom room("Lobby", "A test lobby");
  Player player(3);
  for (int i = 0; i < 3; ++i) {
    player.getInventory().addItem(std::make_unique<LobbyTestItem>());
  }

  testing::internal::CaptureStdout();
  room.onTurnPassed(&player);
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_TRUE(output.empty());
}

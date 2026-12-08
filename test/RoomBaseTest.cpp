#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <utility>

#include "PuzzleBase.hpp"
#include "RoomBase.hpp"
#include "UserInput.hpp"

namespace {
class StubRoom : public RoomBase {
 public:
  StubRoom(std::string t, std::string d) : RoomBase(t, d) {}
  void onTurnPassed(Player*) override {}
};

class StubItem : public ItemBase {
 public:
  explicit StubItem(std::string& n) : ItemBase(n, "stub") {}
  void display() const override {}
  void action() override {}
};

class StubNPC : public NPCBase {
 public:
  StubNPC() : NPCBase("Stub NPC", 1) {}
  void speak() override {}
  void giveItem(Player*) override {}
};

class StubPuzzle : public PuzzleBase {
 public:
  bool getIsSolved() override { return PuzzleBase::getIsSolved(); }
  void interact(Player*, const UserInput&) override {}
};
}  // namespace

TEST(RoomBaseTest, NewRoomHasTitleAndDescription) {
  std::string title = "Test Room";
  std::string description = "This is a test room.";
  StubRoom room(title, description);

  EXPECT_EQ(room.title(), title);
  EXPECT_EQ(room.description(), description);
}

TEST(RoomBaseTest, SetNpcAndPuzzleAreStored) {
  StubRoom room("Test Room", "This is a test room.");
  auto npc = std::make_unique<StubNPC>();
  auto puzzle = std::make_unique<StubPuzzle>();

  room.setNPC(std::move(npc));
  room.setPuzzle(std::move(puzzle));

  EXPECT_NE(room.getNPC(), nullptr);
  EXPECT_NE(room.getPuzzle(), nullptr);
}

TEST(RoomBaseTest, ConnectToAddsConnectedRoom) {
  auto room1 = std::make_shared<StubRoom>("Room 1", "First room");
  auto room2 = std::make_shared<StubRoom>("Room 2", "Second room");

  room1->connectTo(room2);

  auto connectedRooms = room1->getConnectedRooms();
  ASSERT_EQ(connectedRooms.size(), 1);
  EXPECT_EQ(connectedRooms[0], room2);
}

TEST(RoomBaseTest, DestroyedConnectedRoomIsRemovedFromConnectedRooms) {
  auto room1 = std::make_shared<StubRoom>("Room 1", "First room");
  auto room2 = std::make_shared<StubRoom>("Room 2", "Second room");

  room1->connectTo(room2);

  room2.reset();

  auto connectedRooms = room1->getConnectedRooms();
  EXPECT_TRUE(connectedRooms.empty());
}

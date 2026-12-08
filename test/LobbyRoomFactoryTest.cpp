#include <gtest/gtest.h>

#include <memory>
#include <stdexcept>
#include <vector>

#include "DumbNPC.hpp"
#include "EndPuzzle.hpp"
#include "LobbyRoom.hpp"
#include "LobbyRoomFactory.hpp"

namespace {
template <typename T>
bool allRoomsAre(const std::vector<std::shared_ptr<RoomBase>>& rooms) {
  for (const auto& room : rooms) {
    if (dynamic_cast<T*>(room.get()) == nullptr) {
      return false;
    }
  }
  return true;
}
}  // namespace

TEST(LobbyRoomFactoryTest, CreatesRequestedNumberOfLobbyRooms) {
  LobbyRoomFactory factory;
  const auto rooms = factory.createRooms(2);

  ASSERT_EQ(rooms.size(), 2);
  EXPECT_TRUE(allRoomsAre<LobbyRoom>(rooms));
}

TEST(LobbyRoomFactoryTest, RoomsContainCavemanNpcAndEndPuzzle) {
  LobbyRoomFactory factory;
  const auto rooms = factory.createRooms(1);

  ASSERT_EQ(rooms.size(), 1);
  ASSERT_NE(rooms[0]->getNPC(), nullptr);
  EXPECT_NE(dynamic_cast<DumbNPC*>(rooms[0]->getNPC()), nullptr);
  EXPECT_EQ(rooms[0]->getNPC()->getName(), "Caveman");

  ASSERT_NE(rooms[0]->getPuzzle(), nullptr);
  EXPECT_NE(dynamic_cast<EndPuzzle*>(rooms[0]->getPuzzle()), nullptr);
}

TEST(LobbyRoomFactoryTest, RejectsInvalidRoomCounts) {
  LobbyRoomFactory factory;

  EXPECT_THROW(factory.createRooms(0), std::out_of_range);
  EXPECT_THROW(factory.createRooms(-1), std::out_of_range);
  EXPECT_THROW(factory.createRooms(11), std::out_of_range);
}


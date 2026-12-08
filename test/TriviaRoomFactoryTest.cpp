#include <gtest/gtest.h>

#include <memory>
#include <stdexcept>
#include <vector>

#include "GameMasterNPC.hpp"
#include "NumberPuzzle.hpp"
#include "TriviaPuzzle.hpp"
#include "TriviaRoom.hpp"
#include "TriviaRoomFactory.hpp"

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

TEST(TriviaRoomFactoryTest, CreatesRequestedNumberOfTriviaRooms) {
  TriviaRoomFactory factory;
  const auto rooms = factory.createRooms(4);

  ASSERT_EQ(rooms.size(), 4);
  EXPECT_TRUE(allRoomsAre<TriviaRoom>(rooms));
}

TEST(TriviaRoomFactoryTest, RoomsContainNpcAndPuzzleForTheirRoom) {
  TriviaRoomFactory factory;
  const auto rooms = factory.createRooms(3);

  for (std::size_t i = 0; i < rooms.size(); ++i) {
    const auto& room = rooms[i];
    ASSERT_NE(room->getNPC(), nullptr);
    EXPECT_NE(dynamic_cast<GameMasterNPC*>(room->getNPC()), nullptr);
    EXPECT_EQ(room->getNPC()->getName(), "Cave Gamemaster");

    ASSERT_NE(room->getPuzzle(), nullptr);
    if (i == rooms.size() - 1) {
      EXPECT_NE(dynamic_cast<NumberPuzzle*>(room->getPuzzle()), nullptr);
    } else {
      EXPECT_NE(dynamic_cast<TriviaPuzzle*>(room->getPuzzle()), nullptr);
    }
  }
}

TEST(TriviaRoomFactoryTest, RejectsInvalidRoomCounts) {
  TriviaRoomFactory factory;

  EXPECT_THROW(factory.createRooms(0), std::out_of_range);
  EXPECT_THROW(factory.createRooms(-1), std::out_of_range);
  EXPECT_THROW(factory.createRooms(11), std::out_of_range);
}


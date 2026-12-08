#include <gtest/gtest.h>

#include <memory>
#include <stdexcept>
#include <vector>

#include "HealingRoom.hpp"
#include "HealingRoomFactory.hpp"
#include "HealerNPC.hpp"
#include "ScramblePuzzle.hpp"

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

TEST(HealingRoomFactoryTest, CreatesRequestedNumberOfHealingRooms) {
  HealingRoomFactory factory;
  const auto rooms = factory.createRooms(3);

  ASSERT_EQ(rooms.size(), 3);
  EXPECT_TRUE(allRoomsAre<HealingRoom>(rooms));
}

TEST(HealingRoomFactoryTest, RoomsContainHealerNpcAndScramblePuzzle) {
  HealingRoomFactory factory;
  const auto rooms = factory.createRooms(2);

  for (const auto& room : rooms) {
    ASSERT_NE(room->getNPC(), nullptr);
    EXPECT_NE(dynamic_cast<HealerNPC*>(room->getNPC()), nullptr);
    ASSERT_NE(room->getPuzzle(), nullptr);
    EXPECT_NE(dynamic_cast<ScramblePuzzle*>(room->getPuzzle()), nullptr);
  }
}

TEST(HealingRoomFactoryTest, RejectsInvalidRoomCounts) {
  HealingRoomFactory factory;

  EXPECT_THROW(factory.createRooms(0), std::out_of_range);
  EXPECT_THROW(factory.createRooms(-1), std::out_of_range);
  EXPECT_THROW(factory.createRooms(11), std::out_of_range);
}


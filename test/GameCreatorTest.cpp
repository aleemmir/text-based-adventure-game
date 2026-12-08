#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <utility>

#include "GameCreator.hpp"
#include "LobbyRoom.hpp"

namespace {
bool has(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}
}  // namespace

TEST(GameCreatorTest, CreatesPlayerAndStartingLobby) {
  GameCreator creator;

  std::shared_ptr<Player> player = creator.getPlayer();
  ASSERT_NE(player, nullptr);
  EXPECT_EQ(player->getHearts(), 3);
  ASSERT_NE(player->getCurrentRoom(), nullptr);
  EXPECT_NE(dynamic_cast<LobbyRoom*>(player->getCurrentRoom().get()), nullptr);
}

TEST(GameCreatorTest, CreatesExpectedRoomCountAndConnections) {
  GameCreator creator;
  const std::vector<std::shared_ptr<RoomBase>> rooms = creator.getRooms();

  ASSERT_EQ(rooms.size(), 15);

  std::shared_ptr<RoomBase> lobby;
  for (const auto& room : rooms) {
    if (dynamic_cast<LobbyRoom*>(room.get()) != nullptr) {
      lobby = room;
      break;
    }
  }

  ASSERT_NE(lobby, nullptr);
  EXPECT_EQ(lobby->getConnectedRooms().size(), 14);
  EXPECT_EQ(creator.getRooms().size(), 15);
}

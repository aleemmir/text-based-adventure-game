#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <utility>

#include "Player.hpp"

namespace {
class PlayerStubRoom : public RoomBase {
 public:
  PlayerStubRoom(std::string title, std::string description)
      : RoomBase(std::move(title), std::move(description)) {}
  void onTurnPassed(Player*) override {}
};

class PlayerStubItem : public ItemBase {
 public:
  PlayerStubItem() : ItemBase("Potion", "Restores health") {}
  void action() override {}
};

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}
}  // namespace

TEST(PlayerTest, ConstructorSetsInitialState) {
  Player player(2);

  EXPECT_EQ(player.getHearts(), 2);
  EXPECT_FALSE(player.getIsMaxHealth());
  EXPECT_TRUE(player.getIsAlive());
  EXPECT_EQ(player.getInventory().getItems().size(), 0);
  EXPECT_EQ(player.getCurrentRoom(), nullptr);
}

TEST(PlayerTest, ConstructorClampsHeartsToMax) {
  Player player(5);

  EXPECT_EQ(player.getHearts(), 3);
  EXPECT_TRUE(player.getIsMaxHealth());
}

TEST(PlayerTest, ConstructorClampsHeartsToZero) {
  Player player(-2);

  EXPECT_EQ(player.getHearts(), 0);
  EXPECT_FALSE(player.getIsAlive());
}

TEST(PlayerTest, DamageRemovesOneHeart) {
  Player player(3);

  testing::internal::CaptureStdout();
  player.damage();
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_EQ(player.getHearts(), 2);
  EXPECT_FALSE(player.getIsMaxHealth());
  EXPECT_TRUE(contains(output, "-1 Heart!"));
}

TEST(PlayerTest, DamageAtZeroHeartsStaysAtZero) {
  Player player(1);

  testing::internal::CaptureStdout();
  player.damage();
  player.damage();
  testing::internal::GetCapturedStdout();

  EXPECT_EQ(player.getHearts(), 0);
  EXPECT_FALSE(player.getIsAlive());
}

TEST(PlayerTest, HealAddsOneHeart) {
  Player player(1);

  testing::internal::CaptureStdout();
  player.heal();
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_EQ(player.getHearts(), 2);
  EXPECT_TRUE(contains(output, "+1 Heart!"));
}

TEST(PlayerTest, HealAtMaxHeartsStaysAtMax) {
  Player player(3);

  testing::internal::CaptureStdout();
  player.heal();
  testing::internal::GetCapturedStdout();

  EXPECT_EQ(player.getHearts(), 3);
  EXPECT_TRUE(player.getIsMaxHealth());
}

TEST(PlayerTest, CurrentRoomCanBeSetAndRetrieved) {
  Player player(3);
  auto room = std::make_shared<PlayerStubRoom>("Atrium", "The entry atrium");

  player.setCurrentRoom(room);

  EXPECT_EQ(player.getCurrentRoom(), room);
  EXPECT_EQ(player.getCurrentRoom()->title(), "Atrium");
}

TEST(PlayerTest, CurrentRoomTracksUniqueVisitedRoomNames) {
  Player player(3);
  auto atrium = std::make_shared<PlayerStubRoom>("Atrium", "The entry atrium");
  auto library = std::make_shared<PlayerStubRoom>("Library", "Shelves");

  player.setCurrentRoom(atrium);
  player.setCurrentRoom(library);
  player.setCurrentRoom(atrium);

  const std::vector<std::string> expected = {"Atrium", "Library"};
  EXPECT_EQ(player.getRoomsVisited(), expected);
}

TEST(PlayerTest, InventoryIsAccessibleAndRetainsItems) {
  Player player(3);

  player.getInventory().addItem(std::make_unique<PlayerStubItem>());

  ASSERT_EQ(player.getInventory().getItems().size(), 1);
  EXPECT_EQ(player.getInventory().getItems()[0]->getName(), "Potion");
}

TEST(PlayerTest, DisplayIncludesRoomAndPlayerStatus) {
  Player player(2);
  player.setCurrentRoom(
      std::make_shared<PlayerStubRoom>("Vault", "A locked room"));

  testing::internal::CaptureStdout();
  player.display();
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_TRUE(contains(output, "Hearts: 2"));
  EXPECT_TRUE(contains(output, "isAlive: 1"));
  EXPECT_TRUE(contains(output, "Current Room: Vault"));
}

TEST(PlayerTest, SetRoomsVisitedReplacesVisitedList) {
  Player player(3);
  player.setRoomsVisited({"Atrium", "Library"});

  EXPECT_EQ(player.getRoomsVisited().size(), 2);
  EXPECT_EQ(player.getRoomsVisited()[0], "Atrium");
  EXPECT_EQ(player.getRoomsVisited()[1], "Library");
}

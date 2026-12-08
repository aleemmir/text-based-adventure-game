#include <gtest/gtest.h>

#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <utility>

#include "Command.hpp"
#include "Player.hpp"
#include "RoomBase.hpp"

namespace {
class CommandStubItem : public ItemBase {
 public:
  CommandStubItem() : ItemBase("Key", "A small key") {}
  void action() override {}
};

class CommandStubRoom : public RoomBase {
 public:
  CommandStubRoom(std::string title, std::string description)
      : RoomBase(std::move(title), std::move(description)) {}
  void onTurnPassed(Player*) override {}
};

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}
}  // namespace

TEST(CommandTest, LookIgnoresNullRoom) {
  Command command;

  testing::internal::CaptureStdout();
  command.look(nullptr);
  EXPECT_TRUE(testing::internal::GetCapturedStdout().empty());
}

TEST(CommandTest, LookDisplaysRoom) {
  Command command;
  auto room =
      std::make_shared<CommandStubRoom>("Library", "Shelves everywhere");

  testing::internal::CaptureStdout();
  command.look(room);
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_TRUE(contains(output, "Library"));
  EXPECT_TRUE(contains(output, "Shelves everywhere"));
}

TEST(CommandTest, UseItemReportsWhenInventoryIsEmpty) {
  Command command;
  Player player(3);

  std::istringstream input("\n");
  std::streambuf* originalInput = std::cin.rdbuf(input.rdbuf());
  testing::internal::CaptureStdout();
  command.useItemInInventory(&player);
  const std::string output = testing::internal::GetCapturedStdout();
  std::cin.rdbuf(originalInput);

  EXPECT_TRUE(contains(output, "inventory is empty"));
}

TEST(CommandTest, UseItemCanBeCancelled) {
  Command command;
  Player player(3);
  player.getInventory().addItem(std::make_unique<CommandStubItem>());

  std::istringstream input("2\n");
  std::streambuf* originalInput = std::cin.rdbuf(input.rdbuf());
  testing::internal::CaptureStdout();
  command.useItemInInventory(&player);
  const std::string output = testing::internal::GetCapturedStdout();
  std::cin.rdbuf(originalInput);

  EXPECT_TRUE(contains(output, "Choose an item"));
  EXPECT_TRUE(contains(output, "Key"));
  EXPECT_EQ(player.getInventory().getItems().size(), 1);
}

TEST(CommandTest, EnterRoomWithoutConnectionsReportsNoRooms) {
  Command command;
  Player player(3);
  player.setCurrentRoom(std::make_shared<CommandStubRoom>("Alone", "No exits"));

  testing::internal::CaptureStdout();
  command.enterAnotherRoom(&player);
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_TRUE(contains(output, "There are no connected rooms."));
  EXPECT_EQ(player.getCurrentRoom()->title(), "Alone");
}

TEST(CommandTest, EnterRoomCanStayInCurrentRoom) {
  Command command;
  Player player(3);
  auto current = std::make_shared<CommandStubRoom>("Hall", "A starting hall");
  auto next = std::make_shared<CommandStubRoom>("Kitchen", "A connected room");
  current->connectTo(next);
  player.setCurrentRoom(current);

  std::istringstream input("2\n");
  std::streambuf* originalInput = std::cin.rdbuf(input.rdbuf());
  testing::internal::CaptureStdout();
  command.enterAnotherRoom(&player);
  const std::string output = testing::internal::GetCapturedStdout();
  std::cin.rdbuf(originalInput);

  EXPECT_TRUE(contains(output, "Connected rooms"));
  EXPECT_EQ(player.getCurrentRoom(), current);
}

TEST(CommandTest, EnterRoomMarksVisitedDestinations) {
  Command command;
  Player player(3);
  auto current = std::make_shared<CommandStubRoom>("Hall", "A starting hall");
  auto visited = std::make_shared<CommandStubRoom>("Kitchen", "A kitchen");
  auto unvisited = std::make_shared<CommandStubRoom>("Library", "A library");
  current->connectTo(visited);
  current->connectTo(unvisited);
  player.setCurrentRoom(current);
  player.setRoomsVisited({"Kitchen"});

  std::istringstream input("3\n");
  std::streambuf* originalInput = std::cin.rdbuf(input.rdbuf());
  testing::internal::CaptureStdout();
  command.enterAnotherRoom(&player);
  const std::string output = testing::internal::GetCapturedStdout();
  std::cin.rdbuf(originalInput);

  EXPECT_TRUE(contains(output, "1) Kitchen - visited\n"));
  EXPECT_TRUE(contains(output, "2) Library\n"));
  EXPECT_FALSE(contains(output, "2) Library - visited"));
}

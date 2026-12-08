#include <gtest/gtest.h>

#include <memory>
#include <sstream>
#include <string>
#include <utility>

#include "GameController.hpp"

namespace {
bool has(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

class ControllerStubRoom : public RoomBase {
 public:
  ControllerStubRoom(std::string title, std::string description)
      : RoomBase(std::move(title), std::move(description)) {}
  void onTurnPassed(Player*) override {}
};
}  // namespace

TEST(GameControllerTest, ConstructorCreatesPlayerAndRooms) {
  EXPECT_NO_THROW(GameController controller);
}

TEST(GameControllerTest, TalkToNpcReportsWhenNoNpcIsPresent) {
  GameController controller;
  Player player(3);
  player.setCurrentRoom(
      std::make_shared<ControllerStubRoom>("Empty room", "No NPC here."));
  Command commands;
  UserInput userInput;
  GamePresenter gamePresenter;
  GameActionContext context{player, commands, userInput, gamePresenter,
                            controller};
  TalkToNPC action;
  testing::internal::CaptureStdout();

  EXPECT_TRUE(action.action(&context));
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_TRUE(has(output, "There is no NPC here"));
}

TEST(GameControllerTest, PlayPuzzleReportsWhenNoPuzzleIsPresent) {
  GameController controller;
  std::istringstream input("3\n\n");
  std::streambuf* originalInput = std::cin.rdbuf(input.rdbuf());
  testing::internal::CaptureStdout();

  controller.playPuzzle();
  const std::string output = testing::internal::GetCapturedStdout();
  std::cin.rdbuf(originalInput);

  EXPECT_TRUE(has(output, "No puzzle") || has(output, "at least 3 items"));
}

TEST(GameControllerTest, PlayGameRunsUntilTimedRoomKillsPlayer) {
  GameController controller;
  std::istringstream input(
      "2\n11\n"
      "2\n2\n"
      "2\n2\n"
      "2\n2\n"
      "2\n2\n"
      "2\n2\n"
      "2\n2\n"
      "2\n2\n"
      "2\n2\n");
  std::streambuf* originalInput = std::cin.rdbuf(input.rdbuf());
  testing::internal::CaptureStdout();

  controller.playGame();
  const std::string output = testing::internal::GetCapturedStdout();
  std::cin.rdbuf(originalInput);

  EXPECT_TRUE(has(output, "You have spawned in the lobby") ||
              has(output, "Welcome"));
  EXPECT_TRUE(has(output, "GAME OVER") ||
              has(output, "You have 0 hearts left"));
}

TEST(GameControllerTest, PlayGameCanLookAroundAndDieInTimedRoom) {
  GameController controller;
  std::istringstream input(
      "2\n11\n"
      "1\n1\n1\n1\n1\n1\n1\n1\n");
  std::streambuf* originalInput = std::cin.rdbuf(input.rdbuf());
  testing::internal::CaptureStdout();

  controller.playGame();
  const std::string output = testing::internal::GetCapturedStdout();
  std::cin.rdbuf(originalInput);

  EXPECT_TRUE(has(output, "GAME OVER") ||
              has(output, "You have 0 hearts left"));
}

TEST(GameControllerTest, PlayGameCanUseEmptyInventoryAndDieInTimedRoom) {
  GameController controller;
  std::istringstream input(
      "2\n11\n"
      "4\n\n4\n\n4\n\n4\n\n4\n\n4\n\n4\n\n4\n\n");
  std::streambuf* originalInput = std::cin.rdbuf(input.rdbuf());
  testing::internal::CaptureStdout();

  controller.playGame();
  const std::string output = testing::internal::GetCapturedStdout();
  std::cin.rdbuf(originalInput);

  EXPECT_TRUE(has(output, "inventory is empty"));
  EXPECT_TRUE(has(output, "GAME OVER") ||
              has(output, "You have 0 hearts left"));
}

TEST(GameControllerTest, PlayGameCanTalkToNpcAndDieInTimedRoom) {
  GameController controller;
  std::istringstream input(
      "2\n11\n"
      "3\n2\n"
      "3\n2\n"
      "3\n2\n"
      "3\n2\n"
      "3\n2\n"
      "3\n2\n"
      "3\n2\n"
      "3\n2\n");
  std::streambuf* originalInput = std::cin.rdbuf(input.rdbuf());
  testing::internal::CaptureStdout();

  controller.playGame();
  const std::string output = testing::internal::GetCapturedStdout();
  std::cin.rdbuf(originalInput);

  EXPECT_TRUE(has(output, "Would you like to try my puzzle"));
  EXPECT_TRUE(has(output, "GAME OVER") ||
              has(output, "You have 0 hearts left"));
}

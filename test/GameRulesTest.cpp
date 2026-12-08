#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <utility>

#include "GameRules.hpp"
#include "LobbyRoom.hpp"
#include "PuzzleBase.hpp"

namespace {
class RulesStubPuzzle : public PuzzleBase {
 public:
  void interact(Player*, const UserInput&) override {}
  bool getIsSolved() override { return false; }
};

class RulesStubRoom : public RoomBase {
 public:
  RulesStubRoom(std::string title, std::string description)
      : RoomBase(std::move(title), std::move(description)) {}
  void onTurnPassed(Player*) override {}
};

class RulesStubItem : public ItemBase {
 public:
  RulesStubItem(std::string name) : ItemBase(std::move(name), "test item") {}
  void action() override {}
};

bool has(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}
}  // namespace

TEST(GameRulesTest, NoHeartsEndsGameAndDisplaysPlayerDied) {
  Player player(0);
  auto room = std::make_shared<RulesStubRoom>("Test", "A test room");
  room->setPuzzle(std::make_unique<RulesStubPuzzle>());
  player.setCurrentRoom(room);
  GameRules rules;

  testing::internal::CaptureStdout();
  EXPECT_TRUE(rules.isGameOver(&player));
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_TRUE(has(output, "You have 0 hearts left"));
  EXPECT_TRUE(has(output, "You died"));
}

TEST(GameRulesTest, PositiveHeartsWithUnsolvedPuzzleDoesNotEndGame) {
  Player player(2);
  auto room = std::make_shared<RulesStubRoom>("Test", "A test room");
  room->setPuzzle(std::make_unique<RulesStubPuzzle>());
  player.setCurrentRoom(room);
  GameRules rules;

  EXPECT_FALSE(rules.isGameOver(&player));
}

TEST(GameRulesTest, FinalPuzzleNotAllowedOutsideLobby) {
  Player player(3);
  player.setCurrentRoom(
      std::make_shared<RulesStubRoom>("Outside", "Not the lobby"));
  GameRules rules;

  EXPECT_FALSE(rules.isAllowedToAttemptFinalPuzzle(&player));
}

TEST(GameRulesTest, FinalPuzzleNotAllowedWithoutThreeItems) {
  Player player(3);
  auto lobby = std::make_shared<LobbyRoom>("Lobby", "The lobby");
  lobby->setPuzzle(std::make_unique<RulesStubPuzzle>());
  player.setCurrentRoom(lobby);
  player.getInventory().addItem(std::make_unique<RulesStubItem>("One"));
  player.getInventory().addItem(std::make_unique<RulesStubItem>("Two"));
  GameRules rules;

  EXPECT_FALSE(rules.isAllowedToAttemptFinalPuzzle(&player));
}

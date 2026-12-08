#include <gtest/gtest.h>

#include <string>

#include "GamePresenter.hpp"

namespace {
bool has(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

std::string capture(void (GamePresenter::*action)(), GamePresenter* presenter) {
  testing::internal::CaptureStdout();
  (presenter->*action)();
  return testing::internal::GetCapturedStdout();
}
}  // namespace

TEST(GamePresenterTest, DisplaysSpawnInstructions) {
  GamePresenter presenter;
  const std::string output = capture(&GamePresenter::displaySpawnInstructions,
                                      &presenter);

  EXPECT_TRUE(has(output, "Welcome to our text based adventure game"));
}

TEST(GamePresenterTest, DisplaysSpawned) {
  GamePresenter presenter;
  const std::string output =
      capture(&GamePresenter::displaySpawned, &presenter);

  EXPECT_TRUE(has(output, "You have spawned in the lobby"));
}

TEST(GamePresenterTest, PrintsCommandChoices) {
  GamePresenter presenter;
  const std::string output =
      capture(&GamePresenter::printCommandChoices, &presenter);

  EXPECT_TRUE(has(output, "look around the room"));
  EXPECT_TRUE(has(output, "enter a new room"));
  EXPECT_TRUE(has(output, "talk to npc"));
  EXPECT_TRUE(has(output, "Use item in inventory"));
}

TEST(GamePresenterTest, PrintsPuzzleChoice) {
  GamePresenter presenter;
  const std::string output =
      capture(&GamePresenter::printPuzzleChoice, &presenter);

  EXPECT_TRUE(has(output, "1) Attempt Puzzle"));
  EXPECT_TRUE(has(output, "2) Maybe later"));
}

TEST(GamePresenterTest, PrintsPlayerAndGameStatus) {
  GamePresenter presenter;

  std::string output =
      capture(&GamePresenter::printPlayerDied, &presenter);
  EXPECT_TRUE(has(output, "You have 0 hearts left"));
  EXPECT_TRUE(has(output, "You died"));

  output = capture(&GamePresenter::printGameOver, &presenter);
  EXPECT_TRUE(has(output, "GAME OVER"));
}

TEST(GamePresenterTest, PrintsEndPuzzleRestriction) {
  GamePresenter presenter;
  const std::string output =
      capture(&GamePresenter::printNotAllowedToAttemptEndPuzzle, &presenter);

  EXPECT_TRUE(has(output, "at least 3 items"));
  EXPECT_TRUE(has(output, "play this puzzle"));
}

TEST(GamePresenterTest, PrintsPromptHelpAndInventoryMessages) {
  GamePresenter presenter;

  std::string output =
      capture(&GamePresenter::printPromtUserForInput, &presenter);
  EXPECT_TRUE(has(output, "Enter a number"));

  output = capture(&GamePresenter::printHelp, &presenter);
  EXPECT_TRUE(has(output, "Help"));
  EXPECT_TRUE(has(output, "Welcome to our text based adventure game"));

  output = capture(&GamePresenter::printhasSufficientInventorySize,
                   &presenter);
  EXPECT_TRUE(has(output, "aquired enough items"));

  output = capture(&GamePresenter::printhasSufficientInventorySize,
                   &presenter);
  EXPECT_TRUE(output.empty());

  EXPECT_EQ(presenter.getPuzzleChoiceCount(), 2);
}

TEST(GamePresenterTest, ClearsScreenWithoutChangingOutputContract) {
  GamePresenter presenter;

  testing::internal::CaptureStdout();
  presenter.clearScreen();
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_FALSE(output.empty());
  EXPECT_TRUE(has(output, "\033["));
}


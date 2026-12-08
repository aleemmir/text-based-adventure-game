#include <gtest/gtest.h>

#include <iostream>
#include <string>

#include "GameController.hpp"

TEST(GameActionTest, HelpDoesNotConsumeTurn) {
  GameController controller;
  Player player(3);
  Command commands;
  UserInput userInput;
  GamePresenter gamePresenter;
  GameActionContext context{player, commands, userInput, gamePresenter,
                            controller};
  Help action;

  testing::internal::CaptureStdout();
  const bool consumesTurn = action.action(&context);
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_FALSE(consumesTurn);
  EXPECT_NE(output.find("Help:"), std::string::npos);
}

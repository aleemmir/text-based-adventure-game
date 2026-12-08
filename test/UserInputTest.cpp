#include <gtest/gtest.h>

#include <iostream>
#include <sstream>
#include <string>

#include "UserInput.hpp"

namespace {
class CinScope {
 public:
  explicit CinScope(const std::string& input)
      : input_(input), original_(std::cin.rdbuf(input_.rdbuf())) {}
  ~CinScope() { std::cin.rdbuf(original_); }

 private:
  std::istringstream input_;
  std::streambuf* original_;
};

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}
}  // namespace

TEST(UserInputTest, WaitForInputConsumesOneLine) {
  CinScope inputScope("continue\n");
  UserInput input;

  testing::internal::CaptureStdout();
  input.waitForInput();
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_TRUE(contains(output, "Press return to continue..."));
}

TEST(UserInputTest, ValidateInputAcceptsValidChoice) {
  CinScope inputScope("3\n");
  UserInput input;

  EXPECT_EQ(input.validateInput(5), 3);
}

TEST(UserInputTest, ValidateInputRepeatsForInvalidChoice) {
  CinScope inputScope("0\n6\n2\n");
  UserInput input;

  testing::internal::CaptureStdout();
  const int choice = input.validateInput(5);
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_EQ(choice, 2);
  EXPECT_TRUE(contains(output, "Invalid"));
}

TEST(UserInputTest, ReadStringInputReturnsLowercaseText) {
  CinScope inputScope("HeLLo\n");
  UserInput input;
  const std::string prompt = "Name: ";
  std::string value;

  testing::internal::CaptureStdout();
  EXPECT_TRUE(input.readStringInput(&prompt, &value));
  testing::internal::GetCapturedStdout();

  EXPECT_EQ(value, "hello");
}

TEST(UserInputTest, ReadStringInputRejectsEmptyLine) {
  CinScope inputScope("\n");
  UserInput input;
  const std::string prompt = "Name: ";
  std::string value;

  testing::internal::CaptureStdout();
  testing::internal::CaptureStderr();
  EXPECT_FALSE(input.readStringInput(&prompt, &value));
  const std::string stderr =
      testing::internal::GetCapturedStderr();
  testing::internal::GetCapturedStdout();

  EXPECT_TRUE(contains(stderr, "Input cannot be empty."));
}


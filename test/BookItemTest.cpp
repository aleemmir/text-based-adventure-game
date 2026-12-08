#include <gtest/gtest.h>

#include <string>

#include "BookItem.hpp"

namespace {
bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}
}  // namespace

TEST(BookItemTest, ConstructorSetsNameAndDescription) {
  BookItem book("The First Step", "A book about taking chances");

  EXPECT_EQ(book.getName(), "The First Step");
  EXPECT_EQ(book.getDescription(), "A book about taking chances");
}

TEST(BookItemTest, ActionPrintsBookLore) {
  BookItem book("Lore Book", "Contains a quotation");

  testing::internal::CaptureStdout();
  book.action();
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_TRUE(contains(output, "You don't have to see the whole staircase"));
  EXPECT_TRUE(contains(output, "just take the first step."));
  EXPECT_TRUE(contains(output, "Martin Luther King Jr."));
}


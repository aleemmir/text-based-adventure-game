#include <gtest/gtest.h>

#include <iostream>
#include <sstream>
#include <string>

#include "MuddyStickItem.hpp"

class CoutCapture {
 public:
  CoutCapture() : original_(std::cout.rdbuf(output_.rdbuf())) {}
  ~CoutCapture() { std::cout.rdbuf(original_); }

  std::string str() const { return output_.str(); }

 private:
  std::ostringstream output_;
  std::streambuf* original_;
};

TEST(MuddyStickItemTest, DisplaysConfiguredDetailsAndPerformsAction) {
  MuddyStickItem item("Curved stick", "Has a curve", "thick", 10);

  EXPECT_EQ(item.getName(), "Curved stick");
  EXPECT_EQ(item.getDescription(), "Has a curve");

  CoutCapture output;
  item.display();
  item.action();

  const std::string result = output.str();
  EXPECT_NE(result.find("Name: Curved stick"), std::string::npos);
  EXPECT_NE(result.find("~ Has a curve"), std::string::npos);
  EXPECT_NE(result.find("Viscovity of Mud: thick"), std::string::npos);
  EXPECT_NE(result.find("Stick Length in mm: 10"), std::string::npos);
  EXPECT_NE(result.find("You bravely swing the Curved stick around"),
            std::string::npos);
}

TEST(MuddyStickItemTest, PlayerActionUsesTheItemAction) {
  MuddyStickItem item("Curved stick", "Has a curve", "thick", 10);

  CoutCapture output;
  item.playerAction(nullptr);

  EXPECT_NE(output.str().find("You bravely swing the Curved stick around"),
            std::string::npos);
}

namespace {
class MuddyStickTestItem : public ItemBase {
 public:
  MuddyStickTestItem() : ItemBase("Test item", "Test description") {}
  void action() override {}
};
}  // namespace

TEST(MuddyStickItemTest, BaseDisplayAndPlayerActionAreAvailable) {
  MuddyStickTestItem item;

  EXPECT_EQ(item.getName(), "Test item");
  EXPECT_EQ(item.getDescription(), "Test description");

  CoutCapture output;
  item.display();
  item.playerAction(nullptr);

  EXPECT_NE(output.str().find("Name: Test item"), std::string::npos);
  EXPECT_NE(output.str().find("Description: Test description"),
            std::string::npos);
}

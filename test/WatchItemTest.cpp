#include <gtest/gtest.h>



#include "WatchItem.hpp"

TEST(WatchItemTest, ConstructorSetsNameAndDescription) {
  WatchItem watch("Watch", "Check the time");

  EXPECT_EQ(watch.getName(), "Watch");
  EXPECT_EQ(watch.getDescription(), "Check the time");
}

TEST(WatchItemTest, ActionPrintsTimeIsNotNull) {
  WatchItem watch("Watch", "prints time");
  EXPECT_NO_THROW(watch.action());
}


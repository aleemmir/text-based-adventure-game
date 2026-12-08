#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <utility>

#include "Inventory.hpp"
#include "Player.hpp"
#include "SyringeItem.hpp"

namespace {
    bool has(const std::string& text, const std::string& part) {
        return text.find(part) != std::string::npos;
    }
}

TEST(SyringeItemTest, HasNameAndDescription) {
    SyringeItem syringe("Syringe", "Here is a syringe");

    EXPECT_FALSE(syringe.getName().empty());
    EXPECT_FALSE(syringe.getDescription().empty());
}

TEST(SyringeItemTest, AcceptsCustomNameAndDescription) {
      SyringeItem syringe("Cave Syringe", "Restores one heart.");

      EXPECT_EQ(syringe.getName(), "Cave Syringe");
      EXPECT_EQ(syringe.getDescription(), "Restores one heart.");
}

TEST(SyringeItemTest, CanBeAddedAndRemovedFromInventory) {
    Inventory inv;
    auto syringe =
        std::make_unique<SyringeItem>("Syringe", "Here is a syringe");
    ItemBase* raw = syringe.get();
    inv.addItem(std::move(syringe));
    ASSERT_EQ(inv.getItems().size(), 1);

    testing::internal::CaptureStdout();
    inv.removeItem(*raw);
    testing::internal::GetCapturedStdout();

    EXPECT_TRUE(inv.getItems().empty());
}

TEST(SyringeItemTest, DisplayAndActionDescribeSyringe) {
    SyringeItem syringe("Cave Syringe", "Restores one heart.");

    testing::internal::CaptureStdout();
    syringe.display();
    syringe.action();
    const std::string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(has(output, "Name: Cave Syringe"));
    EXPECT_TRUE(has(output, "Description: Restores one heart."));
    EXPECT_TRUE(has(output, "It contains 10 milliliters of mud"));
    EXPECT_TRUE(has(output, "You have restored 1 heart."));
}

TEST(SyringeItemTest, NullPlayerDoesNotUseSyringe) {
    SyringeItem syringe("Cave Syringe", "Restores one heart.");

    testing::internal::CaptureStdout();
    syringe.playerAction(nullptr);
    const std::string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(has(output, "NULL"));
}

TEST(SyringeItemTest, HealsDamagedPlayerOnce) {
    SyringeItem syringe("Cave Syringe", "Restores one heart.");
    Player player(1);

    testing::internal::CaptureStdout();
    syringe.playerAction(&player);
    const std::string firstOutput = testing::internal::GetCapturedStdout();

    EXPECT_EQ(player.getHearts(), 2);
    EXPECT_TRUE(has(firstOutput, "Current hearts: 2"));

    testing::internal::CaptureStdout();
    syringe.playerAction(&player);
    const std::string secondOutput = testing::internal::GetCapturedStdout();

    EXPECT_EQ(player.getHearts(), 2);
    EXPECT_TRUE(has(secondOutput, "already used"));
}

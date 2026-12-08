#include <gtest/gtest.h>

#include <iostream>
#include <memory>
#include <string>
#include <utility>

#include "Inventory.hpp"

namespace {
class InvStubItem : public ItemBase {
 public:
  explicit InvStubItem(std::string name)
      : ItemBase(std::move(name), "") {}

  void display() const override {
    std::cout << "Stub item: " << getName() << std::endl;
  }
  void action() override {}
};

bool has(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}
}  // namespace

TEST(InventoryTest, AddItemKeepsOrderAndIgnoresNull) {
    Inventory inv;
    inv.addItem(nullptr);
    EXPECT_TRUE(inv.getItems().empty());

    inv.addItem(std::make_unique<InvStubItem>("item1"));
    inv.addItem(std::make_unique<InvStubItem>("item2"));

    ASSERT_EQ(inv.getItems().size(), 2);
    EXPECT_EQ(inv.getItems()[0]->getName(), "item1");
    EXPECT_EQ(inv.getItems()[1]->getName(), "item2");
}

TEST(InventoryTest, RemoveItemRemovesCorrectItem) {
    Inventory inv;
    auto item1 = std::make_unique<InvStubItem>("item1");
    auto item2 = std::make_unique<InvStubItem>("item2");
    auto item3 = std::make_unique<InvStubItem>("item3");

    inv.addItem(std::move(item1));
    inv.addItem(std::move(item2));
    inv.addItem(std::move(item3));

    ASSERT_EQ(inv.getItems().size(), 3);

    inv.removeItem(*inv.getItems()[1]);

    ASSERT_EQ(inv.getItems().size(), 2);
    EXPECT_EQ(inv.getItems()[0]->getName(), "item1");
    EXPECT_EQ(inv.getItems()[1]->getName(), "item3");
}

TEST(InventoryTest, RemoveItemDoesNothingIfNotFound) {
    Inventory inv;
    auto item1 = std::make_unique<InvStubItem>("item1");
    auto item2 = std::make_unique<InvStubItem>("item2");

    inv.addItem(std::move(item1));
    inv.addItem(std::move(item2));

    ASSERT_EQ(inv.getItems().size(), 2);

    InvStubItem notInInventory("not_in_inventory");
    inv.removeItem(notInInventory);

    ASSERT_EQ(inv.getItems().size(), 2);
    EXPECT_EQ(inv.getItems()[0]->getName(), "item1");
    EXPECT_EQ(inv.getItems()[1]->getName(), "item2");
}

TEST(InventoryTest, DisplayHandlesEmptyAndNonEmpty) {
    Inventory inv;
    testing::internal::CaptureStdout();
    inv.displayInventory();
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(has(output, "Inventory is empty"));

    inv.addItem(std::make_unique<InvStubItem>("item1"));
    inv.addItem(std::make_unique<InvStubItem>("item2"));

    testing::internal::CaptureStdout();
    inv.displayInventory();
    output = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(has(output, "item1"));
    EXPECT_TRUE(has(output, "item2"));
}

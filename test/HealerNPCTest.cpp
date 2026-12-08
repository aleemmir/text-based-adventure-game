#include <gtest/gtest.h>

#include <memory>
#include <string>

#include "HealerNPC.hpp"
#include "Player.hpp"
#include "SyringeItem.hpp"

namespace {
    bool has(const std::string& text, const std::string& part) {
        return text.find(part) != std::string::npos;
    }
}

TEST(HealerNPCTest, ConstructorSetsNameAndHearts) {
    HealerNPC healer("Healer", 5);

    EXPECT_EQ(healer.getName(), "Healer");
    EXPECT_EQ(healer.getHearts(), 5);
}

TEST(HealerNPCTest, SpeakExplainsTheOffer) {
    std::unique_ptr<NPCBase> healer = std::make_unique<HealerNPC>("Healer", 5);

    testing::internal::CaptureStdout();
    healer->speak();
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(has(output, "Welcome, traveler"));
    EXPECT_TRUE(has(output, "solve this puzzle"));
    EXPECT_TRUE(has(output, "restore 1 heart"));
}

#include <gtest/gtest.h>

#include <memory>
#include <string>

#include "HealingRoom.hpp"

namespace {
    bool has(const std::string& text, const std::string& part) {
        return text.find(part) != std::string::npos;
    }

    std::string shown(HealingRoom* room) {
        testing::internal::CaptureStdout();
        room->display();
        return testing::internal::GetCapturedStdout();
    }
}  // namespace

TEST(HealingRoomTest, EmptyRoomDisplaysOnlyTitleAndDescription) {
    HealingRoom room("Healing Room", "A room with a healer.");

    std::string output = shown(&room);

    EXPECT_TRUE(has(output, "Healing Room"));
    EXPECT_TRUE(has(output, "A room with a healer."));
}

TEST(HealingRoomTest, DisplayShowsEverythingTheRoomHolds) {
    HealingRoom room("Healing Room", "A room with a healer.");
    std::unique_ptr<HealerNPC> healer = std::make_unique<HealerNPC>();
    room.setNPC(std::move(healer));

    std::string output = shown(&room);

    EXPECT_TRUE(has(output, "Healing Room"));
    EXPECT_TRUE(has(output, "A room with a healer."));
    EXPECT_TRUE(has(output, "NPC Name: Healer"));
    EXPECT_TRUE(has(output, "NPC Hearts: 1"));
}

TEST(HealingRoomTest, GettersReturnNullOnNewRoom) {
    HealingRoom room("Healing Room", "A room with a healer.");

    EXPECT_TRUE(room.getConnectedRooms().empty());
    EXPECT_EQ(room.getNPC(), nullptr);
    EXPECT_EQ(room.getPuzzle(), nullptr);
}

TEST(HealingRoomTest, GettersTransferOwnership) {
    HealingRoom room("Healing Room", "A room with a healer.");
    std::unique_ptr<HealerNPC> healer = std::make_unique<HealerNPC>();
    std::unique_ptr<ScramblePuzzle> puzzle =
    std::make_unique<ScramblePuzzle>(0);

    room.setNPC(std::move(healer));
    room.setPuzzle(std::move(puzzle));

    EXPECT_NE(room.getNPC(), nullptr);
    EXPECT_NE(room.getPuzzle(), nullptr);
    EXPECT_EQ(room.getPuzzle(), room.getPuzzle());
}

TEST(HealingRoomTest, SetAndGetScramblePuzzle) {
    HealingRoom room("Healing Room", "A room with a healer.");
    std::unique_ptr<ScramblePuzzle> puzzle =
    std::make_unique<ScramblePuzzle>(0);

    room.setPuzzle(std::move(puzzle));

    EXPECT_NE(room.getPuzzle(), nullptr);
    EXPECT_NE(room.getPuzzle(), nullptr);
}

TEST(HealingRoomTest, NullPlayerDoesNotHeal) {
    HealingRoom room("Healing Room", "A room with a healer.");

    EXPECT_NO_THROW(room.onTurnPassed(nullptr));
}

TEST(HealingRoomTest, DamagedPlayerIsHealedOnce) {
    HealingRoom room("Healing Room", "A room with a healer.");
    Player player(1);

    testing::internal::CaptureStdout();
    room.onTurnPassed(&player);
    const std::string output = testing::internal::GetCapturedStdout();

    EXPECT_EQ(player.getHearts(), 2);
    EXPECT_NE(output.find("restored 1 heart"), std::string::npos);
}

TEST(HealingRoomTest, FullHealthPlayerIsNotHealed) {
    HealingRoom room("Healing Room", "A room with a healer.");
    Player player(3);

    testing::internal::CaptureStdout();
    room.onTurnPassed(&player);
    const std::string output = testing::internal::GetCapturedStdout();

    EXPECT_EQ(player.getHearts(), 3);
    EXPECT_TRUE(output.empty());
}

TEST(HealingRoomTest, HealingRoomCannotHealTwice) {
    HealingRoom room("Healing Room", "A room with a healer.");
    Player firstPlayer(1);
    Player secondPlayer(1);

    testing::internal::CaptureStdout();
    room.onTurnPassed(&firstPlayer);
    room.onTurnPassed(&secondPlayer);
    const std::string output = testing::internal::GetCapturedStdout();

    EXPECT_EQ(firstPlayer.getHearts(), 2);
    EXPECT_EQ(secondPlayer.getHearts(), 1);

    const std::string phrase = "restored 1 heart";
    EXPECT_EQ(output.find(phrase) != std::string::npos, true);
    EXPECT_EQ(output.find(phrase, output.find(phrase) + 1),
              std::string::npos);
}

/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#include <TimedRoomFactory.hpp>
#include <algorithm>
#include <iostream>
#include <random>
#include <stdexcept>

#include "GhostNPC.hpp"
#include "RiddlePuzzle.hpp"


TimedRoomFactory::TimedRoomFactory() {
  nameDescPairs = {
      {"Glowstone Countdown Cavern",
       "A timed room where a glowing countdown challenges you beneath the "
       "cave."},
      {"Crystal Spring Time Trial",
       "A timed room beside an underground spring; solve the challenge before "
       "time runs out."},
      {"Mossy Clockwork Grotto",
       "A timed room hidden in a mossy cavern, where every second matters."},
      {"The Stalactite Stopwatch Hall",
       "A timed room beneath hanging stalactites with a challenge against the "
       "clock."},
      {"Emberstone Timekeeper Chamber",
       "A timed room warmed by glowing stones, with only moments to spare."},
      {"Echoing Deadline Grotto",
       "A timed room where the cave echoes as your time ticks away."},
      {"Moonwell Minute Trial",
       "A timed room beside a moonlit pool, testing how quickly you can solve "
       "the challenge."},
      {"The Fernlight Timer Den",
       "A timed room surrounded by pale ferns, where the clock is always "
       "ticking."},
      {"Mineral Vein Race Against Time",
       "A timed room lined with colorful minerals and a challenge to finish "
       "before time runs out."},
      {"Cave Bloom Countdown Garden",
       "A timed room among underground flowers, with a challenge on the "
       "clock."},
  };

  // NOTE: 42 because Hitchhikers Guide To The Galaxy (brought up in class).
  std::mt19937 generator(42);
  std::shuffle(nameDescPairs.begin(), nameDescPairs.end(), generator);
}

std::vector<std::shared_ptr<RoomBase>> TimedRoomFactory::createRooms(
    int numberOfRooms) {
  std::vector<std::shared_ptr<RoomBase>> retRooms;

  if (numberOfRooms < 1 || numberOfRooms > nameDescPairs.size()) {
    throw std::out_of_range(
        "TimedRoomFactory::createRooms(int numberOfRooms) DEVELOPER ERROR: "
        "Only want so many rooms to be created");
  }

  int killerGhostRoomIndex = numberOfRooms - 1;
  int itemRoomIndex = randomInt.makeRandInt(0, killerGhostRoomIndex - 1);

  for (size_t i = 0; i < numberOfRooms; i++) {
    auto room = std::make_shared<TimedRoom>(nameDescPairs.at(i).first,
                                            nameDescPairs.at(i).second);
    room->setNPC(std::make_unique<GhostNPC>("Cave Ghost", 1));
    room->setPuzzle(std::make_unique<RiddlePuzzle>(i));

    NPCBase* roomNPC = room->getNPC();

    auto* ghost = dynamic_cast<GhostNPC*>(roomNPC);
    const bool isKillerGhostInRoom =
    (ghost != nullptr) && (i == killerGhostRoomIndex);

    if (isKillerGhostInRoom) {
      ghost->setKiller(true);
    }

    if (i == itemRoomIndex) {
      roomNPC->setItem(std::make_unique<WatchItem>(
        "Ancient Watch", "A watch that helps track the passing turns."));
    }

    retRooms.push_back(std::move(room));
  }

  return retRooms;
}

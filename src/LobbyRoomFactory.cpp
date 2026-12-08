/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#include "LobbyRoomFactory.hpp"

#include <algorithm>
#include <iostream>
#include <memory>
#include <random>
#include <stdexcept>

#include "DumbNPC.hpp"
#include "EndPuzzle.hpp"
#include "ItemBase.hpp"
#include "MuddyStickItem.hpp"

LobbyRoomFactory::LobbyRoomFactory() {
  nameDescPairs = {
      {"Glowstone Gathering Hall",
       "A lobby room where warm glowstone lights the cavern entrance."},
      {"Crystal Spring Crossroads",
       "A lobby room beside an underground spring, connecting paths deeper "
       "into the cave."},
      {"Mossy Cavern Commons",
       "A lobby room with moss-covered walls where adventurers can gather."},
      {"The Stalactite Junction",
       "A lobby room beneath hanging stalactites, serving as a meeting point "
       "in the cave."},
      {"Emberstone Welcome Chamber",
       "A lobby room warmed by glowing stones, welcoming travelers "
       "underground."},
      {"Echoing Grotto Meeting Place",
       "A lobby room in a quiet grotto where voices carry through the cavern."},
      {"Moonwell Gathering Place",
       "A lobby room beside a pool reflecting light from a crack in the cave "
       "ceiling."},
      {"The Fernlight Crossing",
       "A lobby room surrounded by pale ferns, with routes branching through "
       "the cave."},
      {"Mineral Vein Central Hall",
       "A lobby room lined with colorful minerals where cave passages meet."},
      {"Cave Bloom Commons",
       "A lobby room among hardy underground flowers, offering a place to "
       "regroup."},
  };

  // NOTE: 42 because Hitchhikers Guide To The Galaxy (brought up in class).
  std::mt19937 generator(42);
  std::shuffle(nameDescPairs.begin(), nameDescPairs.end(), generator);
}

std::vector<std::shared_ptr<RoomBase>> LobbyRoomFactory::createRooms(
    int numberOfRooms) {
  std::vector<std::shared_ptr<RoomBase>> retRooms;

  if (numberOfRooms < 1 || numberOfRooms > nameDescPairs.size()) {
    throw std::out_of_range(
        "LobbyRoomFactory::createRooms(int numberOfRooms) DEVELOPER ERROR: "
        "Only want so many rooms to be created");
  }

  for (size_t i = 0; i < numberOfRooms; i++) {
    auto room = std::make_shared<LobbyRoom>(nameDescPairs.at(i).first,
                                            nameDescPairs.at(i).second);
    room->setNPC(std::make_unique<DumbNPC>("Caveman", 1));

    std::vector<std::unique_ptr<ItemBase>> puzzleItems;
    puzzleItems.push_back(std::make_unique<MuddyStickItem>(
        "Caveman's Muddy Stick", "The infamous weapon of the cavemen dweller.",
        "thick", 10));
    puzzleItems.push_back(std::make_unique<MuddyStickItem>(
        "Caveman's Spare Stick", "A second stick for the arrangement puzzle.",
        "thin", 8));
    puzzleItems.push_back(std::make_unique<MuddyStickItem>(
        "Caveman's Worn Stick",
        "A weathered stick kept for the arrangement puzzle.", "thin", 8));
    room->setPuzzle(std::make_unique<EndPuzzle>(std::move(puzzleItems)));

    retRooms.push_back(std::move(room));
  }

  return retRooms;
}

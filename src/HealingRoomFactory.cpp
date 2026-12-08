/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#include <HealingRoomFactory.hpp>
#include <algorithm>
#include <iostream>
#include <random>
#include <stdexcept>

#include "HealerNPC.hpp"
#include "ScramblePuzzle.hpp"


HealingRoomFactory::HealingRoomFactory() {
  nameDescPairs = {
      {"Glowstone Recovery Chamber", "A healing room lit by warm glowstone."},
      {"Crystal Spring Clinic",
       "A healing room beside a clear underground spring."},
      {"Mossy Haven",
       "A healing room tucked into a soft, moss-covered cavern."},
      {"The Stalactite Sanctuary",
       "A healing room sheltered beneath hanging stalactites."},
      {"Emberstone Infirmary",
       "A healing room warmed by glowing stones in the cave wall."},
      {"Echoing Rest Grotto",
       "A healing room in a quiet grotto where gentle echoes soothe you."},
      {"Moonwell Refuge",
       "A healing room near a pool reflecting light from a crack above."},
      {"The Fernlight Ward",
       "A healing room surrounded by pale ferns deep underground."},
      {"Mineral Vein Retreat",
       "A healing room nestled beside colorful mineral veins."},
      {"Cave Bloom Sanctuary",
       "A healing room filled with hardy flowers growing underground."},
  };

  // NOTE: 42 because Hitchhikers Guide To The Galaxy (brought up in class).
  std::mt19937 generator(42);
  std::shuffle(nameDescPairs.begin(), nameDescPairs.end(), generator);
}

std::vector<std::shared_ptr<RoomBase>> HealingRoomFactory::createRooms(
    int numberOfRooms) {
  std::vector<std::shared_ptr<RoomBase>> retRooms;

  if (numberOfRooms < 1 || numberOfRooms > nameDescPairs.size()) {
    throw std::out_of_range(
        "HealingRoomFactory::createRooms(int numberOfRooms) DEVELOPER ERROR: "
        "Only want so many rooms to be created");
  }

  int itemRoomIndex = randomInt.makeRandInt(0, numberOfRooms - 1);

  for (size_t i = 0; i < numberOfRooms; i++) {
    auto room = std::make_shared<HealingRoom>(nameDescPairs.at(i).first,
                                            nameDescPairs.at(i).second);
    room->setNPC(std::make_unique<HealerNPC>("Cave Physician", 1));
    room->setPuzzle(std::make_unique<ScramblePuzzle>(i));

    NPCBase* roomNPC = room->getNPC();
    if (i == itemRoomIndex) {
      roomNPC->setItem(std::make_unique<SyringeItem>("Cave Syringe",
      "Restores 1 heart"));
    }

    retRooms.push_back(std::move(room));
  }

  return retRooms;
}

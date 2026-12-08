/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#include <TriviaRoomFactory.hpp>
#include <algorithm>
#include <iostream>
#include <random>
#include <stdexcept>

#include "GameMasterNPC.hpp"
#include "TriviaPuzzle.hpp"
#include "NumberPuzzle.hpp"

TriviaRoomFactory::TriviaRoomFactory() {
  nameDescPairs = {
      {"Glowstone Quiz Cavern",
       "A trivia room where glowstone illuminates the questions."},
      {"Crystal Spring Challenge",
       "A trivia room beside an underground spring, filled with tricky "
       "questions."},
      {"Mossy Riddle Grotto",
       "A trivia room tucked in a mossy cavern, ready to test your knowledge."},
      {"The Stalactite Quiz Hall",
       "A trivia room beneath hanging stalactites, echoing with questions."},
      {"Emberstone Question Chamber",
       "A trivia room warmed by glowing stones and packed with brainteasers."},
      {"Echoing Trivia Grotto",
       "A trivia room where every answer echoes through the cave."},
      {"Moonwell Knowledge Pool",
       "A trivia room beside a moonlit pool, where knowledge is put to the "
       "test."},
      {"The Fernlight Quiz Den",
       "A trivia room surrounded by pale ferns and curious questions."},
      {"Mineral Vein Brain Teaser",
       "A trivia room lined with colorful minerals and challenging questions."},
      {"Cave Bloom Question Garden",
       "A trivia room among underground flowers, blooming with questions."},
  };

  // NOTE: 42 because Hitchhikers Guide To The Galaxy (brought up in class).
  std::mt19937 generator(42);
  std::shuffle(nameDescPairs.begin(), nameDescPairs.end(), generator);
}

std::vector<std::shared_ptr<RoomBase>> TriviaRoomFactory::createRooms(
    int numberOfRooms) {
  std::vector<std::shared_ptr<RoomBase>> retRooms;

  if (numberOfRooms < 1 || numberOfRooms > nameDescPairs.size()) {
    throw std::out_of_range(
        "TriviaRoomFactory::createRooms(int numberOfRooms) DEVELOPER ERROR: "
        "Only want so many rooms to be created");
  }

  int itemRoomIndex = randomInt.makeRandInt(0, numberOfRooms - 1);

  for (size_t i = 0; i < numberOfRooms; i++) {
    auto room = std::make_shared<TriviaRoom>(nameDescPairs.at(i).first,
                                            nameDescPairs.at(i).second);
    room->setNPC(std::make_unique<GameMasterNPC>(
      "Cave Gamemaster", 1));

    if (i == numberOfRooms - 1) {
      room->setPuzzle(std::make_unique<NumberPuzzle>());
    } else {
      room->setPuzzle(std::make_unique<TriviaPuzzle>(i));
    }

    NPCBase* roomNPC = room->getNPC();
    if (i == itemRoomIndex) {
      roomNPC->setItem(std::make_unique<BookItem>(
          "Cave Chronicles", "Read this whenever you feel like giving up"));
    }

    retRooms.push_back(std::move(room));
  }

  return retRooms;
}

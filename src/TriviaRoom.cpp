/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#include "TriviaRoom.hpp"

#include <iostream>
#include <string>
#include <vector>

const std::vector<std::string> TriviaRoom::tauntTemplates_ = {
    "{npc} shakes their head disapprovingly.",
    "The walls of {room} quake with disappointment.",
    "{npc} taps their foot impatiently.",
    "A slow, mocking clap echoes through {room}.",
    "{npc} sighs. \"I've seen cave rats answer faster.\"",
    "Dust falls from the ceiling of {room}, as if the cave itself is bored.",
    "{npc} flips through a dusty book of answers, smirking.",
    "Whispers fill {room}: \"Wrong... wrong... wrong...\""};

void TriviaRoom::onTurnPassed(Player* player) {
  if (player == nullptr) {
    return;
  }

  auto* puzzle = getPuzzle();
  auto* npc = getNPC();

  if (puzzle && npc && puzzle->getIsSolved() == false) {
    const int lastIndex = static_cast<int>(tauntTemplates_.size()) - 1;
    std::string message =
        tauntTemplates_.at(randomInt_.makeRandInt(0, lastIndex));
    std::size_t npcPosition = message.find("{npc}");
    if (npcPosition != std::string::npos) {
      message.replace(npcPosition, 5, npc->getName());
    }
    std::size_t roomPos = message.find("{room}");
    if (roomPos != std::string::npos) {
      message.replace(roomPos, 6, title());
    }
    std::cout << message << "\n";
  }
}

bool TriviaRoom::allPuzzlesSolved() { return true; }

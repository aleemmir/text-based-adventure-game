/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#include "RoomBase.hpp"

#include <algorithm>
#include <iostream>
#include <utility>

#include "PuzzleBase.hpp"

RoomBase::RoomBase(std::string title, std::string description)
    : title_(title), description_(description) {}

RoomBase::~RoomBase() = default;

std::string RoomBase::title() { return title_; }
std::string RoomBase::description() { return description_; }

void RoomBase::display() {
  std::cout << "\nTitle: " << title() << "\nDescription: " << description()
            << "\n";

  NPCBase* roomNPC = getNPC();
  if (roomNPC) {
    roomNPC->display();
  }
  displayRooms();
}

void RoomBase::displayRooms() {
  std::cout << "Connected rooms: ";
  for (const auto& room : getConnectedRooms()) {
    if (room) {
      std::cout << "- " << room->title();
    }
  }
  std::cout << '\n';
}

void RoomBase::setItem(std::unique_ptr<ItemBase> newItem) {
  item_ = move(newItem);
}

NPCBase* RoomBase::getNPC() { return npc_.get(); }

void RoomBase::setNPC(std::unique_ptr<NPCBase> npc) { npc_ = std::move(npc); }

PuzzleBase* RoomBase::getPuzzle() { return puzzle_.get(); }

void RoomBase::setPuzzle(std::unique_ptr<PuzzleBase> puzzle) {
  puzzle_ = std::move(puzzle);
}

void RoomBase::connectTo(const std::shared_ptr<RoomBase>& room) {
  if (!room) {
    return;
  }

  const bool alreadyConnected =
      std::any_of(connectedRooms_.begin(), connectedRooms_.end(),
                  [&room](const auto& connectedRoom) {
                    return connectedRoom.lock() == room;
                  });
  if (alreadyConnected) {
    return;
  }

  connectedRooms_.push_back(room);
}

std::vector<std::shared_ptr<RoomBase>> RoomBase::getConnectedRooms() const {
  std::vector<std::shared_ptr<RoomBase>> rooms;

  for (const auto& connectedRoom : connectedRooms_) {
    if (auto room = connectedRoom.lock()) {
      rooms.push_back(std::move(room));
    }
  }

  return rooms;
}

PuzzleBase* RoomBase::getPuzzle() const { return puzzle_.get(); }

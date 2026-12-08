/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#include "Command.hpp"

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

#include "GamePresenter.hpp"
#include "ItemBase.hpp"
#include "Player.hpp"
#include "RoomBase.hpp"

using std::cout;

void Command::look(std::shared_ptr<RoomBase> room) {
  if (room) room->display();
}

void Command::enterAnotherRoom(Player* player) {
  const auto connectedRooms = player->getCurrentRoom()->getConnectedRooms();
  if (connectedRooms.empty()) {
    cout << "There are no connected rooms.\n";
    return;
  }

  // choosing connected room
  cout << "Connected rooms:\n";
  const auto roomsVisited = player->getRoomsVisited();
  for (std::size_t index = 0; index < connectedRooms.size(); ++index) {
    const std::string roomName = connectedRooms[index]->title();
    cout << index + 1 << ") " << roomName;
    if (std::find(roomsVisited.begin(), roomsVisited.end(), roomName) !=
        roomsVisited.end()) {
      cout << " - visited";
    }
    cout << '\n';
  }
  cout << connectedRooms.size() + 1 << ") Stay in this room\n";
  cout << "Choose a room: ";
  const int roomChoice =
      userInput.validateInput(static_cast<int>(connectedRooms.size()) + 1);
  if (roomChoice == static_cast<int>(connectedRooms.size()) + 1) {
    return;
  }

  auto room = connectedRooms[roomChoice - 1];
  player->setCurrentRoom(std::move(room));
  GamePresenter gamePresenter;
  gamePresenter.clearScreen();
  cout << "You entered " << player->getCurrentRoom()->title() << ".\n";
}

void Command::useItemInInventory(Player* player) {
  const auto& items = player->getInventory().getItems();
  if (items.empty()) {
    cout << "Your inventory is empty.\n";
    userInput.waitForInput();
    return;
  }

  cout << "Choose an item to use:\n";
  for (std::size_t index = 0; index < items.size(); ++index) {
    cout << index + 1 << ") " << items[index]->getName() << '\n';
  }
  cout << items.size() + 1 << ") Don't use an item\n";

  const int itemChoice =
      userInput.validateInput(static_cast<int>(items.size()) + 1);
  if (itemChoice == static_cast<int>(items.size()) + 1) {
    return;
  }

  ItemBase* item = items[itemChoice - 1].get();
  item->display();
  item->playerAction(player);
}

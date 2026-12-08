/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#include "Player.hpp"

#include <algorithm>
#include <iostream>
#include <utility>

using std::cout;

Player::Player(int hearts) { this->hearts = std::clamp(hearts, 0, maxHearts); }

Inventory& Player::getInventory() { return playerInventory; }

std::shared_ptr<RoomBase> Player::getCurrentRoom() const { return currentRoom; }

void Player::setCurrentRoom(std::shared_ptr<RoomBase> room) {
  if (room) {
    const std::string roomName = room->title();
    if (std::find(roomsVisited.begin(), roomsVisited.end(), roomName) ==
        roomsVisited.end()) {
      roomsVisited.push_back(roomName);
    }
  }
  currentRoom = std::move(room);
}

std::vector<std::string> Player::getRoomsVisited() { return roomsVisited; }

void Player::setRoomsVisited(std::vector<std::string> newRoomsVisited) {
  roomsVisited = newRoomsVisited;
}

int Player::getHearts() const { return hearts; }

bool Player::getIsMaxHealth() const { return hearts == maxHearts; }

bool Player::getIsAlive() const { return hearts > 0; }

int Player::getHearts() { return hearts; }

int Player::setHearts(int newHearts) {
  int heartsBefore = hearts;
  hearts = std::clamp(newHearts, 0, maxHearts);
  if (newHearts > maxHearts) {
    std::cout << "\nYou already have full hearts!" << "\n";
  }

  return hearts - heartsBefore;
}

bool Player::damage() {
  int diff = setHearts(hearts - 1);
  if (diff != 0) {
    cout << "\n" << "-1 Heart!" << "\n";
    return true;
  }
  return false;
}

bool Player::heal() {
  int diff = setHearts(hearts + 1);
  if (diff != 0) {
    cout << "\n" << "+1 Heart!" << "\n";
    return true;
  }
  return false;
}

void Player::display() {
  cout << "\n-------Player-------" << name << "\nHearts: " << hearts
       << "\nisAlive: " << getIsAlive()
       << "\nCurrent Room: " << currentRoom->title() << std::endl;
  playerInventory.displayInventory();
}

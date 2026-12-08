/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <memory>
#include <string>
#include <vector>

#include "Inventory.hpp"
#include "RoomBase.hpp"

/**
 * @brief The player character in the game.
 *
 * A Player tracks the room they are in, the items they carry, their hearts
 * and whether they are still alive.
 *
 * @see Inventory
 * @see RoomBase
 */

class Player {
 private:
  /// @brief The room the player is currently in.
  std::shared_ptr<RoomBase> currentRoom;

  /// @brief The items the player is carrying.
  Inventory playerInventory;

  /// @brief The number of hearts the player has left.
  int hearts;
  int maxHearts = 3;

  /// @brief The players name.
  std::string name;

  // @brief list of current rooms visited
  std::vector<std::string> roomsVisited;

  /**
   * @brief Sets the players current hearts
   * @param newHearts The new number of hearts.
   * @return The difference, which could change if clamped.
   */
  int setHearts(int newHearts);

 public:
  // NOTE: Intentionally only damaging or healing by 1 heart.
  bool damage();
  bool heal();

  /**
   * @brief Constructs a player with the given amount of hearts.
   * @param hearts The number of hearts the player starts with.
   */
  explicit Player(int hearts);

  /// @brief Destroys the player.
  ~Player() {}

  /**
   * @brief Gives access to the players inventory
   * @return A reference to the players inventory.
   */
  Inventory& getInventory();

  /**
   * @brief Gets the room the player is currently in.
   * @return The current room.
   */
  std::shared_ptr<RoomBase> getCurrentRoom() const;

  /**
   * @brief Gets the vector of the rooms the user has visited.
   * @return The vector of rooms visited.
   */
  std::vector<std::string> getRoomsVisited();

  /**
   * @brief Gets the number of hearts the player has.
   * @return The player's hearts
   */
  int getHearts() const;

  /**
   * @brief Compares the max number of hearts to the players current hearts
   * @return The Boolean indicating if max health.
   */
  bool getIsMaxHealth() const;

  /**
   * @brief Reports whether the player is alive.
   * @return true if the player is alive, false otherwise.
   */
  bool getIsAlive() const;

  /**
   * @brief Moves the player into the current room
   * @param room The room the player is in now.
   */
  void setCurrentRoom(std::shared_ptr<RoomBase> room);

  /**
   * @brief Updates the rooms visited vector.
   * @param roomsVisited the list of rooms visited by the player
   */
  void setRoomsVisited(std::vector<std::string> roomsVisited);

  /**
   * @brief Gets the players current hearts.
   * @return The players hearts.
   */
  int getHearts();

  /**
   * @brief Displays the player's status.
   */
  void display();
};

#endif

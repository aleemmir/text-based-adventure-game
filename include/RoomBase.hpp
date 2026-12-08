/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#ifndef ROOMBASE_HPP
#define ROOMBASE_HPP

#include <memory>
#include <string>
#include <vector>

#include "ItemBase.hpp"
#include "NPCBase.hpp"

// forward declaration of player
class Player;
class PuzzleBase;

/**
 * @brief Base class for every room is the game.
 *
 * A room has a title, a description, and can hold one NPC and one puzzle.
 * Rooms can be connected to each other so that the player can move between
 * them. Specific kinds of rooms, such as HealingRoom, derive from this class.
 *
 * @see ItemBase
 * @see NPCBase
 * @see PuzzleBase
 */
class RoomBase {
 public:
  /**
   * @brief Constructs a room.
   * @param title The title of the room.
   * @param description The description that is shown when the room is
   * displayed.
   */
  RoomBase(std::string title, std::string description);
  /// @brief Virtual destructor so derived rooms are destroyed correctly.
  virtual ~RoomBase();

  /**
   * @brief Gets the title of the room.
   * @return The title.
   */
  std::string title();

  /**
   * @brief Gets the description of the room.
   * @return The description.
   */
  std::string description();

  /**
   * @brief Prints the room.
   *
   * Prints the title and description, then the NPC, the connected
   * rooms, and the puzzle instructions. Each derived room decides exactly
   * what is printed.
   */
  void display();

  void displayRooms();

  void setItem(std::unique_ptr<ItemBase> item);

  /**
   * @brief Removes the item from the room and gives it to the caller.
   *
   * Use this when the player picks up the item. The room no longer holds an
   * item afterwards
   *
   * @return The item, or nullptr if the room had none.
   */
  std::unique_ptr<ItemBase> takeItem();

  /**
   * @brief Gets the NPC in the room.
   * @return A pointer to the NPC, or nullptr if there is none. The room
   * keeps ownership.
   */
  NPCBase* getNPC();

  /**
   * @brief Sets the NPC in the room, replacing any existing NPC.
   * @param npc The NPC to place, Ownership moves to the room.
   */
  void setNPC(std::unique_ptr<NPCBase> npc);

  /**
   * @brief Gets the puzzle in the room.
   * @return A pointer to the puzzle, or nullptr if there is none. The room
   * keeps ownership.
   */
  PuzzleBase* getPuzzle();

  /**
   * @brief Sets the puzzle in the room, replacing any existing puzzle.
   * @param puzzle The puzzle to place. Ownership moves to the room.
   */
  void setPuzzle(std::unique_ptr<PuzzleBase> puzzle);

  /**
   * @brief Connects this room to another room.
   * @param room The room to connect to.
   */
  void connectTo(const std::shared_ptr<RoomBase>& room);

  /**
   * @brief Gets the rooms connected to this one.
   * @return The connected rooms that still exist. Rooms that have
   * been destroyed are left out.
   */
  std::vector<std::shared_ptr<RoomBase>> getConnectedRooms() const;

  /**
   * @brief Gets the puzzle in the room from a const room.
   * @return A pointer to the puzzle, or nullptr if there is none.
   */
  PuzzleBase* getPuzzle() const;

  virtual void onTurnPassed(Player* player) = 0;

 private:
  /// @brief The item in the room, or nullptr if there is none.
  std::unique_ptr<ItemBase> item_;

  /// @brief Weak references to the rooms that this room leads to.
  std::vector<std::weak_ptr<RoomBase>> connectedRooms_;

  /// @brief The NPC in the room, or nullptr if there is none.
  std::unique_ptr<NPCBase> npc_;

  /// @brief The puzzle in the room, or nullptr if there is none.
  std::unique_ptr<PuzzleBase> puzzle_;

  /// @brief The title of the room.
  std::string title_;

  /// @brief The description of the room.
  std::string description_;
};
#endif

/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#ifndef Command_H_INCLUDED
#define Command_H_INCLUDED

#include <memory>

#include "UserInput.hpp"

class ItemBase;
class Player;
class RoomBase;

/**
 * @brief The actions a player can perform in the game.
 * @see Player
 * @see RoomBase
 * @see ItemBase
 */
class Command {
 private:
  UserInput userInput;

 public:
  /**
   * @brief Displays the given room to the player.
   * @param room The room to look at. Shared so the caller keeps its copy.
   */
  void look(std::shared_ptr<RoomBase> room);

  /**
   * @brief Moves the player into the given room.
   * @param player Pointer to the player who enters. Not owned by Command.
   */
  void enterAnotherRoom(Player* player);

  /**
   * @brief Allows user to select an inventory item to use.
   * @param player Pointer to the player who enters. Not owned by Command.
   */
  void useItemInInventory(Player* player);
};
#endif

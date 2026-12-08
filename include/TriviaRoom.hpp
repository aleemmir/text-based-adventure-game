/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#ifndef TRIVIAROOM_HPP
#define TRIVIAROOM_HPP

#include <memory>
#include <string>
#include <vector>

#include "BookItem.hpp"
#include "GameMasterNPC.hpp"
#include "Player.hpp"
#include "RandInt.hpp"
#include "RoomBase.hpp"
#include "TriviaPuzzle.hpp"

/**
 * @brief A room where the player answers trivia puzzles.
 * @see RoomBase
 * @see TriviaPuzzle
 * @see GameMasterNPC
 * @see BookItem
 */
class TriviaRoom : public RoomBase {
 public:
  /**
   * @brief Constructs a TriviaRoom with the given title and description.
   * @param title The title of the room.
   * @param description A brief description of the room.
   */
  TriviaRoom(std::string title, std::string description)
      : RoomBase(title, description) {}

  /**
   * @brief Reports whether all puzzles in the room have been solved.
   * @return True if all puzzles are solved, false otherwise.
   */
  bool allPuzzlesSolved();

  /**
   * @brief Prints a random taunt while the room's puzzle is unsolved
   * @param player The player in the room.
   */
  void onTurnPassed(Player* player) override;

 private:
  /**
   * @brief Messages that can be shown while the puzzle is unsolved
   * "{npc}" is replaced with the NPC's name and "{room}" with the room's
   * title, so the same messages work for every TriviaRoom.
   */
  static const std::vector<std::string> tauntTemplates_;

  /// @brief Used to pick which taunt is shown.
  RandInt randomInt_;
};
#endif

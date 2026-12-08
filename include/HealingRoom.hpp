/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#ifndef HEALINGROOM_HPP
#define HEALINGROOM_HPP

#include <memory>
#include <string>
#include <vector>

#include "HealerNPC.hpp"
#include "Player.hpp"
#include "RandInt.hpp"
#include "RoomBase.hpp"
#include "ScramblePuzzle.hpp"
#include "SyringeItem.hpp"

/**
 * @brief A room where the player can solve a puzzle to be healed.
 *
 * A HealingRoom holds a HealerNPC, a ScramblePuzzle, a SyringeItem and a
 * pointer to the room that it leads to. RoomBase owns the puzzle and NPC;
 * the other room contents are owned by this class.
 *
 * @see RoomBase
 * @see HealerNPC
 * @see ScramblePuzzle
 * @see SyringeItem
 */
class HealingRoom : public RoomBase {
 public:
  /**
   * @brief Constructs an empty HealingRoom.
   * @param title The title of the room
   * @param description The description shown when the room is displayed.
   */
  HealingRoom(std::string title, std::string description)
      : RoomBase(title, description) {}

  void onTurnPassed(Player* player) override;

 private:
  static const std::vector<std::string> healMessages_;
  RandInt randomInt_;
  bool hasHealed_ = false;
};

#endif

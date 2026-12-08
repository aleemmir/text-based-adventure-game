/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#ifndef DUMBNPC_HPP
#define DUMBNPC_HPP

#include <memory>
#include <string>
#include <vector>

#include "ItemBase.hpp"
#include "NPCBase.hpp"
#include "Player.hpp"
#include "RandInt.hpp"

/**
 * @class DumbNPC DumbNPC.hpp "DumbNPC.hpp"
 * @brief NPC that is dumb
 */
class DumbNPC : public NPCBase {
 private:
  std::unique_ptr<ItemBase> item;

  /// @brief Lines from Jabberwocky by Lewis Carroll (public domain)
  static const std::vector<std::string> verses_;

  /// @brief Used to pick which verse is said
  RandInt randomInt_;

 public:
  DumbNPC(std::string name, int hearts);

  void speak() override;

  void babble();
  void slap();
};

#endif

/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#include "DumbNPC.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "ItemBase.hpp"
#include "MuddyStickItem.hpp"
#include "Player.hpp"
using std::cout, std::move, std::make_unique;

DumbNPC::DumbNPC(std::string name, int hearts) : NPCBase(name, hearts) {}

const std::vector<std::string> DumbNPC::verses_ = {
    "'Twas brillig, and the slithy toves did gyre and gimble in the wabe.",
    "All mimsy were the borogoves, and the mome raths outgrabe.",
    "Beware the Jabberwock, my son! The jaws that bite, the claws that catch!",
    "Beware the Jubjub bird, and shun the frumious Bandersnatch!",
    "He took his vorpal sword in hand; long time the manxome foe he sought.",
    "So rested he by the Tumtum tree and stood awhile in thought.",
    "The Jabberwock, with eyes of flame, came whiffling through the tulgey "
    "wood!",
    "One, two! One, two! And through and through the vorpal blade went "
    "snicker-snack!",
    "And hast thou slain the Jabberwock? Come to my arms, my beamish boy!",
    "O frabjous day! Callooh! Callay! He chortled in his joy."};

void DumbNPC::speak() { babble(); }

void DumbNPC::babble() {
  const int lastIndex = static_cast<int>(verses_.size()) - 1;
  cout << verses_.at(randomInt_.makeRandInt(0, lastIndex)) << "\n";
}

void DumbNPC::slap() {
  cout << getName() << " has slapped themself tenderly." << "\n";
}

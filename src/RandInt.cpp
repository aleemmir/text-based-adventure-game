/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#include <random>
#include "RandInt.hpp"

RandInt::RandInt() {
}

int RandInt::makeRandInt(int low, int high) {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<> distrib(low, high);
  int random_int = distrib(gen);
  return random_int;
}

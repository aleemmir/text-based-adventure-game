/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#ifndef RANDINT_H_INCLUDED
#define RANDINT_H_INCLUDED

/**
 * @brief Generates random integers withing a range.
 */
class RandInt {
 public:
 /**
  * @brief Constructs a RandInt.
  */
  RandInt();

  /**
   * @brief Generates a random int between two values.
   * @param low The lowest value that can be returned.
   * @param high The highest that can be returned.
   * @return A random integer from @p to @p high.
   * @p low is greater than @p high.
   */
  int makeRandInt(int low, int high);
};
#endif

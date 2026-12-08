#include <gtest/gtest.h>
#include <set>
#include <map>

#include "RandInt.hpp"

namespace {
RandInt randint;
}

TEST(RandIntTest, StaysWithinInclusiveBounds) {
  const int min = 10;
  const int max = 20;
  for (int i = 0; i < 1000; ++i) {
    const int value = randint.makeRandInt(min, max);
    EXPECT_GE(value, min);
    EXPECT_LE(value, max);
  }
}

TEST(RandIntTest, ReturnsExactValueWhenBoundsAreEqual) {
  EXPECT_EQ(randint.makeRandInt(5, 5), 5);
  EXPECT_EQ(randint.makeRandInt(0, 0), 0);
  EXPECT_EQ(randint.makeRandInt(-42, -42), -42);
}

TEST(RandIntTest, HandlesNegativeAndMixedRanges) {
  const int min = -15;
  const int max = -5;
  for (int i = 0; i < 500; ++i) {
    const int value = randint.makeRandInt(min, max);
    EXPECT_GE(value, min);
    EXPECT_LE(value, max);
  }

  for (int i = 0; i < 500; ++i) {
    const int value = randint.makeRandInt(-10, 10);
    EXPECT_GE(value, -10);
    EXPECT_LE(value, 10);
  }
}

TEST(RandIntTest, ProducesAllValuesInSmallRange) {
  const int min = 1;
  const int max = 5;
  std::set<int> generatedValues;

  for (int i = 0; i < 500; ++i) {
    generatedValues.insert(randint.makeRandInt(min, max));
  }

  EXPECT_EQ(generatedValues.size(), 5);
  for (int expected = min; expected <= max; ++expected) {
    EXPECT_TRUE(generatedValues.count(expected)) <<
    "Missing value: " << expected;
  }
}

TEST(RandIntTest, RoughlyUniformDistribution) {
  const int min = 0;
  const int max = 3;
  const int iterations = 10000;
  std::map<int, int> counts;

  for (int i = 0; i < iterations; ++i) {
    counts[randint.makeRandInt(min, max)]++;
  }

  const double expected = iterations / 4.0;
  const double tolerance = expected * 0.15;

  for (int value = min; value <= max; ++value) {
    EXPECT_NEAR(counts[value], expected, tolerance);
  }
}

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include <algorithm>

#include "functions.h"

TEST_CASE("Extracts the range from the string") {
    CHECK(extractRangeFromString("123-321") == Range{123, 321});
}

TEST_CASE("Check if the id is inside the ranges") {
    std::vector<Range> fresh_ranges = {{1, 10}, {20, 30}, {50, 100}};

    CHECK(isFreshIngredient(fresh_ranges, 5));
    CHECK(isFreshIngredient(fresh_ranges, 50));
    CHECK(isFreshIngredient(fresh_ranges, 1));
    CHECK(!isFreshIngredient(fresh_ranges, 15));
    CHECK(!isFreshIngredient(fresh_ranges, 0));
}

TEST_CASE("Check if the Range comperators work as expected") {
    std::vector<Range> fresh_ranges = {{1, 10}, {2, 5}, {1, 15},
                                       {10, 20}, {25, 30}};
    std::vector<Range> fresh_ranges_sorted = {{1, 15}, {1, 10}, {2, 5},
                                              {2, 5}, {10, 20}, {25, 30}};

    sort(fresh_ranges.begin(), fresh_ranges.end());

    std::cout << "Sorted: ";
    for (Range range : fresh_ranges) {
        std::cout << "{" << range.start << ", " << range.end << "}, ";
    }
    std::cout << '\n';

    CHECK(fresh_ranges == fresh_ranges_sorted);
}

TEST_CASE("Check if we get the number of unique fresh ingredient IDs") {
    std::vector<Range> fresh_ranges = {{1, 10}, {2, 5}, {1, 15},
                                       {10, 20}, {25, 30}, {30, 32}};

    CHECK(getNumberOfFreshIngredientIDs(fresh_ranges) == 28);
}

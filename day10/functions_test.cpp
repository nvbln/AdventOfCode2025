#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include "functions.h"

TEST_CASE("Correctly extracts goal state of varying sizes from string") {
    CHECK(extractGoalStateFromLine("[.##.]") == ".##.");
    CHECK(extractGoalStateFromLine("[.......]") == ".......");
}

TEST_CASE("Check if array is correctly extracted from string") {
    CHECK(extractArrayFromString("1") == std::vector<int> {1});
    CHECK(extractArrayFromString("1,2,3,4") == std::vector<int> {1, 2, 3, 4});
    CHECK(extractArrayFromString("123,456,789") == std::vector<int> {123, 456, 789});
}

TEST_CASE("Check if buttons are correctly extracted from string") {
    CHECK(extractButtonsFromLine("(1) (2,3) (6,7,8)") == std::vector<std::vector<int>> {{1}, {2, 3}, {6, 7, 8}});
}

TEST_CASE("Check if state is changed as expected on button press") {
    CHECK(applyButtonToState("....", {0}) == "#...");
    CHECK(applyButtonToState("....", {0, 1, 2, 3}) == "####");
    CHECK(applyButtonToState(".##.", {0, 1, 2, 3}) == "#..#");
}

TEST_CASE("Check if empty state is set correctly") {
    CHECK(getEmptyState(".##.") == "....");
}

TEST_CASE("Check if buttons are converted to matrix correctly") {
    std::vector<std::vector<int>> buttons = {
        {3}, {1, 3}, {2}, {2, 3}, {0, 2}, {0, 1}
    };

    std::vector<std::vector<int>> expectedMatrix = {
        {0, 0, 0, 0, 1, 1},
        {0, 1, 0, 0, 0, 1},
        {0, 0, 1, 1, 1, 0},
        {1, 1, 0, 1, 0, 0}
    };

    CHECK(convertButtonsToMatrix(buttons, std::vector<int>{3, 5, 4, 7}) == expectedMatrix);
}

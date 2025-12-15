#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include "functions.h"

TEST_CASE("Check whether no beam splitting gives back 0") {
    std::vector<std::vector<char>> map = {
        {'.', '.', 'S', '.', '.'},
        {'.', '.', '.', '.', '.'}
    }; 

    CHECK(beamTrace(map, 0, 2) == 0);
}

TEST_CASE("Check whether one splitter gives back 1") {
    std::vector<std::vector<char>> map = {
        {'.', '.', 'S', '.', '.'},
        {'.', '.', '^', '.', '.'}
    }; 

    CHECK(beamTrace(map, 0, 2) == 1);
}

TEST_CASE("Check whether an unreachable splitter is not counted") {
    std::vector<std::vector<char>> map = {
        {'.', '.', 'S', '.', '.'},
        {'^', '.', '^', '.', '.'}
    }; 

    CHECK(beamTrace(map, 0, 2) == 1);
}

TEST_CASE("Check whether multiple splitters are counted") {
    std::vector<std::vector<char>> map = {
        {'.', '.', 'S', '.', '.'},
        {'.', '.', '^', '.', '.'},
        {'.', '^', '.', '^', '.'},
        {'.', '.', '.', '.', '.'}
    }; 

    CHECK(beamTrace(map, 0, 2) == 3);
}

TEST_CASE("Check whether multiple splitters are counted") {
    std::vector<std::vector<char>> map = {
        {'.', '.', 'S', '.', '.'},
        {'.', '.', '^', '.', '.'},
        {'.', '.', '.', '.', '.'},
        {'.', '^', '.', '^', '.'},
        {'.', '.', '.', '.', '.'}
    }; 

    CHECK(beamTrace(map, 0, 2) == 3);
}

TEST_CASE("Check whether duplicates are not counted") {
    std::vector<std::vector<char>> map = {
        {'.', '.', 'S', '.', '.'},
        {'.', '.', '^', '.', '.'},
        {'.', '.', '.', '.', '.'},
        {'.', '^', '.', '^', '.'},
        {'.', '.', '^', '.', '.'}
    }; 

    CHECK(beamTrace(map, 0, 2) == 4);
}

TEST_CASE("Check whether duplicates are counted for many-worlds") {
    std::vector<std::vector<char>> map = {
        {'.', '.', 'S', '.', '.'},
        {'.', '.', '^', '.', '.'},
        {'.', '.', '.', '.', '.'},
        {'.', '^', '.', '^', '.'},
        {'.', '.', '^', '.', '.'}
    }; 

    // Initialise pathTrackedMap, set numbers to -1 for not traversed.
    std::vector<std::vector<long>> pathTrackedMap(map.size(), std::vector<long>(map[0].size(), -1));

    CHECK(beamTrace2(map, pathTrackedMap, 0, 2) == 6);
}

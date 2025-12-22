#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include <cmath>
#include <unordered_set>

#include "functions.h"

TEST_CASE("Coords are correctly extracted from string") {
    std::string str = "123,456";
    CHECK(getCoordsFromString("123,456") == Coords{123, 456});
}

TEST_CASE("Rectangle surface area is calculated correctly") {
    CHECK(getSurfaceAreaOfTwoCoords({10, 10}, {5, 5}) == 36);
    CHECK(getSurfaceAreaOfTwoCoords({0, 0}, {1, 1}) == 4);
}

TEST_CASE("Check if we can see if a point is in an edge") {
    Edge edge{{1, 1}, {10, 1}};
    CHECK(isCoordInEdge(edge, {5, 1}));
    CHECK(isCoordInEdge(edge, {10, 1}));
    CHECK(isCoordInEdge(edge, {1, 1}));
    CHECK(!isCoordInEdge(edge, {11, 1}));
    CHECK(!isCoordInEdge(edge, {1, 2}));
}

TEST_CASE("Check if we can see if a point is in any edge") {
    std::vector<Coords> coords = {{0, 0}, {0, 10}, {10, 10}, {10, 0}};
    std::vector<Edge> edges = convertCoordsToEdges(coords);
    
    CHECK(isCoordInAnyEdge(edges, {0, 0}));
    CHECK(isCoordInAnyEdge(edges, {10, 0}));
    CHECK(isCoordInAnyEdge(edges, {0, 5}));

    CHECK(!isCoordInAnyEdge(edges, {1, 5}));
    CHECK(!isCoordInAnyEdge(edges, {5, 1}));
    CHECK(!isCoordInAnyEdge(edges, {11, 11}));
}

TEST_CASE("Check whether getAllBorderCoords returns the correct coordinates") {
    std::vector<Coords> counterClockwiseCoords = {{1, 1}, {2, 1}, {2, 2}, {1, 2}};
    std::vector<Edge> counterClockwiseEdges = convertCoordsToEdges(counterClockwiseCoords);
    std::vector<Coords> expectedBorderCoords = {
            {1, 0}, {2, 0}, {3, 1}, {3, 2}, {1, 3}, {2, 3}, {0, 1}, {0, 2}
    };

    std::vector<Coords> borderCoords = getAllBorderCoords(counterClockwiseEdges);
    CHECK(borderCoords == expectedBorderCoords);
}

TEST_CASE("Check whether all border coords are given back for rectangle") {
    std::vector<Coords> expectedCoords = {
        {1, 1}, {1, 2}, {1, 3}, {1, 1}, {2, 1}, {3, 1}, {3, 1}, {3, 2}, {3, 3}, {1, 3}, {2, 3}, {3, 3}
    };

    std::vector<Coords> rectCoords = getRectangleCoords({1, 1}, {3, 3});
    CHECK(rectCoords == expectedCoords);
}

TEST_CASE("Check whether commonElementsInVectors works") {
    std::vector<Coords> v1 = {{1, 3}, {2, 3}, {3, 3}};
    std::vector<Coords> v2 = {{0, 3}, {1, 3}};
    std::vector<Coords> v3 = {{4, 3}, {5, 3}};

    std::unordered_set lookup(v1.begin(), v1.end());

    CHECK(commonElementsInVectors(v2, lookup));
    CHECK(!commonElementsInVectors(v3, lookup));
}

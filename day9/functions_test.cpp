#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include <cmath>

#include "functions.h"

TEST_CASE("Coords are correctly extracted from string") {
    std::string str = "123,456";
    CHECK(getCoordsFromString("123,456") == Coords{123, 456});
}

TEST_CASE("Rectangle surface area is calculated correctly") {
    CHECK(getSurfaceAreaOfTwoCoords({10, 10}, {5, 5}) == 36);
    CHECK(getSurfaceAreaOfTwoCoords({0, 0}, {1, 1}) == 4);
}

TEST_CASE("Check if all X coords are given and sorted") {
    std::vector<Coords> coords = {{0, 1}, {1, 2}, {2, 3}, {2, 5}, {5, 4}, {2, 1}};

    CHECK(findCoordsOnCurrentX(coords, 2) == std::vector<Coords> {{2, 1}, {2, 3}, {2, 5}});
}

TEST_CASE("Check if all X coords are given and sorted") {
    std::vector<Coords> coords = {{0, 1}, {1, 2}, {3, 2}, {5, 2}, {5, 4}, {1, 2}};

    CHECK(findCoordsOnCurrentY(coords, 2) == std::vector<Coords> {{1, 2}, {1, 2}, {3, 2}, {5, 2}});
}

/*TEST_CASE("Check if valid rectangle from example is recognised as valid") {
    std::vector<Coords> coords = {{7, 1}, {11, 1}, {11, 7}, {9, 7}, {9, 5}, {2, 5}, {2, 3}, {7, 3}};
    CHECK(isRectangleValid(coords, 6, 4));
}*/

TEST_CASE("Check if x within range can be detected") {
    Edge edge{{0, 5}, {10, 5}};
    CHECK(doesEdgeContainX(edge, 5));
    CHECK(!doesEdgeContainX(edge, 0));
    CHECK(!doesEdgeContainX(edge, 10));
    CHECK(!doesEdgeContainX(edge, 15));
}

TEST_CASE("Check if y within range can be detected") {
    Edge edge{{5, 0}, {5, 10}};
    CHECK(doesEdgeContainY(edge, 5));
    CHECK(!doesEdgeContainY(edge, 0));
    CHECK(!doesEdgeContainY(edge, 10));
    CHECK(!doesEdgeContainY(edge, 15));
}

TEST_CASE("Check if it detects edges are perpendicular/parallel correctly") {
    Edge horizontal1{{0, 5}, {10, 5}};
    Edge horizontal2{{0, 2}, {10, 2}};
    Edge vertical1{{0, 2}, {0, 10}};
    Edge vertical2{{10, 0}, {10, 2}};

    CHECK(areEdgesPerpendicular(horizontal1, vertical1));
    CHECK(areEdgesPerpendicular(horizontal1, vertical2));
    CHECK(areEdgesPerpendicular(vertical1, horizontal2));
    CHECK(areEdgesPerpendicular(vertical2, horizontal2));

    CHECK(!areEdgesPerpendicular(horizontal1, horizontal2));
    CHECK(!areEdgesPerpendicular(vertical1, vertical2));
}

TEST_CASE("Check if it can detect edges crossing rectangles") {
    std::vector<Edge> rectangleEdges = {
        Edge{{2, 1}, {2, 4}},
        Edge{{2, 4}, {6, 4}},
        Edge{{6, 4}, {6, 1}},
        Edge{{6, 1}, {2, 1}},
    };

    // X-edges
    CHECK(doesEdgeCrossRectangle(rectangleEdges, {{0, 3}, {8, 3}}));
    CHECK(doesEdgeCrossRectangle(rectangleEdges, {{0, 3}, {4, 3}}));
    CHECK(!doesEdgeCrossRectangle(rectangleEdges, {{0, 3}, {1, 3}}));
    CHECK(!doesEdgeCrossRectangle(rectangleEdges, {{0, 8}, {8, 8}}));

    // Y-edges
    CHECK(doesEdgeCrossRectangle(rectangleEdges, {{3, 0}, {3, 6}}));
    CHECK(doesEdgeCrossRectangle(rectangleEdges, {{3, 0}, {3, 3}}));
    CHECK(!doesEdgeCrossRectangle(rectangleEdges, {{4, 5}, {4, 10}}));
    CHECK(!doesEdgeCrossRectangle(rectangleEdges, {{8, 0}, {8, 8}}));

    // Hitting the edge doesn't count as crossing.
    CHECK(!doesEdgeCrossRectangle(rectangleEdges, {{1, 1}, {8, 1}}));
    CHECK(!doesEdgeCrossRectangle(rectangleEdges, {{2, 1}, {2, 4}}));

    // Inside does count as crossing
    CHECK(doesEdgeCrossRectangle(rectangleEdges, {{3, 2}, {3, 3}}));
    CHECK(doesEdgeCrossRectangle(rectangleEdges, {{3, 2}, {5, 2}}));

    // Same for inside + on the border
    CHECK(doesEdgeCrossRectangle(rectangleEdges, {{3, 1}, {3, 3}}));
    CHECK(doesEdgeCrossRectangle(rectangleEdges, {{2, 2}, {5, 2}}));
}

TEST_CASE("Check if rectangle from above + extra edges do not cross rectangle") {
   std::vector<Coords> coords = {
        {2, 1}, {2, 4}, {4, 4}, {4, 7}, {5, 7}, {5, 4}, {6, 4}, {6, 1}}; 
    
    CHECK(!doesAnyEdgeCrossRectangle(coords, 0, 6));
}

TEST_CASE("Check if we can detect edges on top of other edges") {
    
}

// TODO: Depending on the final test, this may have to be solved.
/*TEST_CASE("Check if rectangle from above + extra edges do cross rectangle") {
   std::vector<Coords> coords = {
        {2, 1}, {2, 4}, {3, 4}, {3, 2}, {4, 2}, {4, 4}, {6, 4}, {6, 1}}; 
    
    CHECK(doesAnyEdgeCrossRectangle(coords, 0, 6));
}*/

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
    
    CHECK(isCoordInAnyEdge(coords, {0, 0}));
    CHECK(isCoordInAnyEdge(coords, {10, 0}));
    CHECK(isCoordInAnyEdge(coords, {0, 5}));

    CHECK(!isCoordInAnyEdge(coords, {1, 5}));
    CHECK(!isCoordInAnyEdge(coords, {5, 1}));
    CHECK(!isCoordInAnyEdge(coords, {11, 11}));
}

TEST_CASE("Check if we hit any coords when traversing the x-axis") {
    std::vector<Coords> coords = {{1, 1}, {1, 2}, {2, 3}, {4, 4}, {5, 4}};

    CHECK(hitsCoordOnWayToZeroX(coords, {6, 4}));
    CHECK(!hitsCoordOnWayToZeroX(coords, {3, 4}));
}

TEST_CASE("Check if we hit any coords when traversing the y-axis") {
    std::vector<Coords> coords = {{1, 1}, {2, 1}, {3, 2}, {4, 4}, {4, 5}};

    CHECK(hitsCoordOnWayToZeroY(coords, {4, 6}));
    CHECK(!hitsCoordOnWayToZeroY(coords, {4, 3}));
}

TEST_CASE("Check that only the right edges count for getNumEdgesToZeroX") {
    Edge parallelEdge{{9, 10}, {4, 10}};
    Edge missingEdgeInX{{11, 10}, {20, 10}};
    Edge missingEdgeInY{{4, 11}, {4, 15}};
    Edge hittingEdge{{4, 5}, {4, 15}};

    std::vector<Edge> edges = {parallelEdge, missingEdgeInX, missingEdgeInY, hittingEdge};

    CHECK(getNumEdgesToZeroX(edges, {10, 10}) == 1);
}

TEST_CASE("Check that only the right edges count for getNumEdgesToZeroY") {
    Edge parallelEdge{{10, 9}, {10, 4}};
    Edge missingEdgeInX{{10, 11}, {10, 20}};
    Edge missingEdgeInY{{11, 4}, {15, 4}};
    Edge hittingEdge{{5, 4}, {15, 4}};

    std::vector<Edge> edges = {parallelEdge, missingEdgeInX, missingEdgeInY, hittingEdge};

    CHECK(getNumEdgesToZeroY(edges, {10, 10}) == 1);
}

TEST_CASE("Check that it knows whether a point is in a polygon") {
    std::vector<Coords> coords = {
        {4, 1}, {4, 4}, {2, 4}, {2, 6}, {9, 6}, {9, 4}, {6, 4}, {6, 1}     
    };

    CHECK(isPointInsidePolygon(coords, {4, 5}));
    CHECK(isPointInsidePolygon(coords, {3, 5}));
    CHECK(isPointInsidePolygon(coords, {6, 5}));
    CHECK(isPointInsidePolygon(coords, {5, 2}));

    CHECK(!isPointInsidePolygon(coords, {4, 7}));
    CHECK(!isPointInsidePolygon(coords, {3, 3}));
    CHECK(!isPointInsidePolygon(coords, {4, 0}));
    CHECK(!isPointInsidePolygon(coords, {8, 2}));
    CHECK(!isPointInsidePolygon(coords, {2, 2}));

    // Now switch the axis, to ensure that axis-alignment does not play a role.
    coords = {
        {1, 4}, {4, 4}, {4, 2}, {6, 2}, {6, 9}, {4, 9}, {4, 6}, {1, 6}     
    };

    CHECK(isPointInsidePolygon(coords, {5, 4}));
    CHECK(isPointInsidePolygon(coords, {5, 3}));
    CHECK(isPointInsidePolygon(coords, {5, 6}));
    CHECK(isPointInsidePolygon(coords, {2, 5}));

    CHECK(!isPointInsidePolygon(coords, {7, 4}));
    CHECK(!isPointInsidePolygon(coords, {3, 3}));
    CHECK(!isPointInsidePolygon(coords, {0, 4}));
    CHECK(!isPointInsidePolygon(coords, {2, 8}));
    CHECK(!isPointInsidePolygon(coords, {2, 2}));

    coords = {
        {4, 1}, {4, 4}, {2, 4}, {2, 7}, {9, 7}, {9, 5}, {6, 5}, {6, 1}     
    };
}

TEST_CASE("Whether rectangle is completely within the polygon") {
    std::vector<Coords> coords = {
        {4, 1}, {4, 4}, {2, 4}, {2, 7}, {9, 7}, {9, 5}, {6, 5}, {6, 1}     
    };

    /*CHECK(rectangleIsCompletelyWithinPolygon(coords, 0, 6));
    CHECK(rectangleIsCompletelyWithinPolygon(coords, 3, 6));
    CHECK(rectangleIsCompletelyWithinPolygon(coords, 3, 5));

    CHECK(!rectangleIsCompletelyWithinPolygon(coords, 7, 2));
    CHECK(!rectangleIsCompletelyWithinPolygon(coords, 2, 4));
    CHECK(!rectangleIsCompletelyWithinPolygon(coords, 0, 4));

    // Now switch the axis, to ensure that axis-alignment does not play a role.
    coords = {
        {1, 4}, {4, 4}, {4, 2}, {7, 2}, {7, 9}, {5, 9}, {5, 6}, {1, 6}     
    };

    CHECK(rectangleIsCompletelyWithinPolygon(coords, 6, 0));
    CHECK(rectangleIsCompletelyWithinPolygon(coords, 6, 3));
    CHECK(rectangleIsCompletelyWithinPolygon(coords, 5, 3));

    CHECK(!rectangleIsCompletelyWithinPolygon(coords, 2, 7));
    CHECK(!rectangleIsCompletelyWithinPolygon(coords, 4, 2));
    CHECK(!rectangleIsCompletelyWithinPolygon(coords, 4, 0));*/

    // Check that it detects a "C"
    coords = {
        {2, 1}, {2, 7}, {4, 7}, {4, 3}, {6, 3}, {6, 7}, {8, 7}, {8, 1}
    };

    CHECK(!rectangleIsCompletelyWithinPolygon(coords, 7, 1));
}

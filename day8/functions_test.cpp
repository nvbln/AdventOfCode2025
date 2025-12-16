#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include <cmath>

#include "functions.h"

TEST_CASE("Comma-split coords are correctly converted to int array") {
    CHECK(getCoordsFromString("123,456,789") == std::vector<int> {123, 456, 789});
}

TEST_CASE("Create JunctionBox based on coords in string") {
    JunctionBox box;
    box.x = 123;
    box.y = 456;
    box.z = 789;
    CHECK(createJunctionBoxFromCoords("123,456,789") == box);
}

TEST_CASE("Check whether the distance between two boxes is calculated correctly") {
    JunctionBox box1;
    JunctionBox box2;
    box1.x = 0;
    box2.x = 3;
    box1.y = 0;
    box2.y = 0;
    box1.z = 0;
    box2.z = 0;

    CHECK(calculateDistanceBetweenBoxes(box1, box2) == 3);

    box2.y = 3;
    box2.z = 3; 

    CHECK(calculateDistanceBetweenBoxes(box1, box2) == (float) std::sqrt(27));

    box2.x = 0;
    box2.y = 0;
    box2.z = 0;
    CHECK(calculateDistanceBetweenBoxes(box1, box2) == 0);
}

TEST_CASE("Check whether the correct circuit index is returned when finding JunctionBox") {
    JunctionBox box1{1, 2, 3};
    JunctionBox box2{1, 1, 1};
    JunctionBox box3{1, 2, 2};
    JunctionBox box4{1, 3, 3};
    JunctionBox box5{3, 2, 3};
    JunctionBox box6{5, 2, 3};
    
    std::vector<std::vector<JunctionBox>> circuits = {
        {box1, box2, box3, box4},
        {box5, box6}
    };

    CHECK(isInCircuit(circuits, box1) == 0);
    CHECK(isInCircuit(circuits, box6) == 1);
    CHECK(isInCircuit(circuits, JunctionBox {0, 0, 0}) == -1);
}

TEST_CASE("Check whether merges are done correctly") {
    JunctionBox box1{1, 2, 3};
    JunctionBox box2{1, 1, 1};
    JunctionBox box3{1, 2, 2};
    JunctionBox box4{1, 3, 3};
    JunctionBox box5{3, 2, 3};
    JunctionBox box6{5, 2, 3};
    
    std::vector<std::vector<JunctionBox>> circuits = {
        {box1, box2, box3, box4},
        {box5, box6}
    };

    CHECK(mergeCircuits(circuits, 0, 1) == std::vector<std::vector<JunctionBox>> {{box1, box2, box3, box4, box5, box6}});

    CHECK(mergeCircuits(circuits, 1, 0) == std::vector<std::vector<JunctionBox>> {{box1, box2, box3, box4, box5, box6}});
}

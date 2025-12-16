#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <iostream>
#include <vector>

struct JunctionBox {
    int x;
    int y;
    int z;

    bool operator==(const JunctionBox& other) const {
        return x == other.x && y == other.y && z == other.z;
    }
};

struct JunctionBoxDistance {
    float distance;
    JunctionBox box1;
    JunctionBox box2;

    bool operator==(const JunctionBoxDistance& other) const {
        return box1 == other.box1 && box2 == other.box2;
    }

    bool operator>(const JunctionBoxDistance& other) const {
        return distance > other.distance;
    }

    bool operator<(const JunctionBoxDistance& other) const {
        return distance < other.distance;
    }
};

std::vector<int> getCoordsFromString(std::string str);

JunctionBox createJunctionBoxFromCoords(std::string str);

float calculateDistanceBetweenBoxes(JunctionBox box1, JunctionBox box2);

int isInCircuit(std::vector<std::vector<JunctionBox>> circuits, JunctionBox box);

bool circuitSizeComp(std::vector<JunctionBox> circuit1, std::vector<JunctionBox> circuit2);

std::vector<std::vector<JunctionBox>> mergeCircuits(
        std::vector<std::vector<JunctionBox>> circuits,
        int circuit1,
        int circuit2);
#endif

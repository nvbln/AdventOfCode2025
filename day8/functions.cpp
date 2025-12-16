#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

#include "functions.h"

std::vector<int> getCoordsFromString(std::string str) {
    std::vector<int> tokens;
    size_t posStart = 0;
    size_t posEnd = 0;
    
    while((posEnd = str.find(",", posStart)) != std::string::npos) {
        std::string currentSubString = str.substr(posStart, posEnd - posStart);
        tokens.push_back(std::stoi(currentSubString));
        posStart = posEnd + 1;
    }

    tokens.push_back(std::stoi(str.substr(posStart)));

    return tokens;
}

JunctionBox createJunctionBoxFromCoords(std::string str) {
    std::vector<int> coords = getCoordsFromString(str);
    JunctionBox box;
    box.x = coords[0];
    box.y = coords[1];
    box.z = coords[2];

    return box;
}

float calculateDistanceBetweenBoxes(JunctionBox box1, JunctionBox box2) {
    return std::sqrt(std::pow(box1.x - box2.x, 2) 
                   + std::pow(box1.y - box2.y, 2) 
                   + std::pow(box1.z - box2.z, 2)
    );
}

int isInCircuit(std::vector<std::vector<JunctionBox>> circuits, JunctionBox box) {
    /* If it is in a circuit, returns the circuit index, otherwise returns -1 */
    for (int i = 0; i < circuits.size(); i++) {
        if (std::find(circuits[i].begin(), circuits[i].end(), box) != circuits[i].end()) {
            return i;
        }
    }

    return -1;
} 

bool circuitSizeComp(std::vector<JunctionBox> circuit1, std::vector<JunctionBox> circuit2) {
    return circuit1.size() > circuit2.size();
}

std::vector<std::vector<JunctionBox>> mergeCircuits(
        std::vector<std::vector<JunctionBox>> circuits,
        int circuit1,
        int circuit2) {
    std::vector<JunctionBox> &box1Vector = circuits[circuit1];
    std::vector<JunctionBox> &box2Vector = circuits[circuit2];
    if (box1Vector.size() > box2Vector.size()) {
        box1Vector.insert(box1Vector.end(), box2Vector.begin(), box2Vector.end());
        circuits.erase(circuits.begin() + circuit2);
    } else {
        box2Vector.insert(box2Vector.end(), box1Vector.begin(), box1Vector.end());
        circuits.erase(circuits.begin() + circuit1);
    }

    return circuits;
}

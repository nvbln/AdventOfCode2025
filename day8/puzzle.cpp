#include <iostream>
#include <vector>
#include <algorithm>

#include "functions.h"

int main() {
    std::string inputLine;

    std::vector<JunctionBox> boxes;

    while(getline(std::cin, inputLine)) {
        if (inputLine.length() <= 0) {
            continue;
        }

        boxes.push_back(createJunctionBoxFromCoords(inputLine));
    }

    std::vector<JunctionBoxDistance> boxDistances;
    
    for (int i = 0; i < boxes.size(); i++) {
        for (int j = 0; j < boxes.size(); j++) {
            // Rule to prevent doubles (i.e. 1,4 and 4,1) and self-connections (i.e. 1,1)
            if (i > j) {
                float distance = calculateDistanceBetweenBoxes(boxes[i], boxes[j]);
                boxDistances.push_back(JunctionBoxDistance{distance, boxes[i], boxes[j]});
            }
        }
    } 

    // Sort the boxes.
    sort(boxDistances.begin(), boxDistances.end());

    std::vector<std::vector<JunctionBox>> circuits;
    long lastXMultiplication = -1;
    //for (int i = 0; i < 1000; i++) { // For part 1
    for (int i = 0; i < boxDistances.size(); i++) { // For part 2
        JunctionBoxDistance boxDistance = boxDistances[i];
#ifdef DEBUG
        std::cout << "Box distance between: ";
        std::cout << "{" << boxDistance.box1.x << ",";
        std::cout << boxDistance.box1.y << "," << boxDistance.box1.z << "}";
        std::cout << " and ";
        std::cout << "{" << boxDistance.box2.x << ",";
        std::cout << boxDistance.box2.y << "," << boxDistance.box2.z << "}";
        std::cout << ": " << boxDistance.distance << '\n';
#endif
        int box1Circuit = isInCircuit(circuits, boxDistance.box1);
        int box2Circuit = isInCircuit(circuits, boxDistance.box2);

        if (box1Circuit != -1 && box1Circuit == box2Circuit) {
            // Skip connection if they are already in the same circuit
            continue;
        }

        if (box1Circuit != -1 && box2Circuit != -1) {
            circuits = mergeCircuits(circuits, box1Circuit, box2Circuit);
        } else if (box1Circuit != -1 && box2Circuit == -1) {
            // Add box2 to the circuit of box1.
            circuits[box1Circuit].push_back(boxDistance.box2);
        } else if (box1Circuit == -1 && box2Circuit != -1) {
            // Add box1 to the circuit of box2.
            circuits[box2Circuit].push_back(boxDistance.box1);
        } else if (box1Circuit == -1 && box2Circuit == -1) {
            // Add a new circuit.
            circuits.push_back({boxDistance.box1, boxDistance.box2});
        }

        lastXMultiplication = (long) boxDistance.box1.x * (long) boxDistance.box2.x;
    }

    std::cout << "LastXMultiplication (only for part 2): " << lastXMultiplication << '\n';

    // Sort the circuits by size.
    sort(circuits.begin(), circuits.end(), circuitSizeComp);

#ifdef DEBUG
    for (std::vector<JunctionBox> circuit : circuits) {
        std::cout << "Cluster size: " << circuit.size() << '\n';
        std::cout << "Containing boxes: ";
        for (JunctionBox box : circuit) {
            std::cout << "{" << box.x << "," << box.y << "," << box.z << "}";
        }
        std::cout << '\n';
    }

    std::cout << "Num circuits: " << circuits.size() << "\n";
#endif

    std::cout << "Answer (only for part 1): ";
    std::cout << circuits[0].size() * circuits[1].size() * circuits[2].size() << '\n';

    return 0;
}


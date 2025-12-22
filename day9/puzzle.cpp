#include <iostream>
#include <vector>
#include <unordered_set>

#include "functions.h"

int main() {
    std::string inputLine;

    std::vector<Coords> coords;

    while(getline(std::cin, inputLine)) {
        if (inputLine.length() <= 0) {
            continue;
        }

        coords.push_back(getCoordsFromString(inputLine));
    }

    std::cout << "Orientation of the polygon: " << determinePolygonOrientation(coords) << '\n';
    std::vector<Coords> borderCoords = getAllBorderCoords(convertCoordsToEdges(coords));
    std::unordered_set<Coords> borderCoordsHashSet(borderCoords.begin(), borderCoords.end());

    long biggestSurfaceArea = -1;
    for (int i = 0; i < coords.size(); i++) {
        for (int j = 0; j < coords.size(); j++) {
            // Skip duplicates (i.e. 4,1 and 1,4) and self-calculations (i.e. 1,1).
            if (i > j) {
                long surfaceArea = getSurfaceAreaOfTwoCoords(coords[i], coords[j]);
                if (surfaceArea > biggestSurfaceArea) {
                    std::vector<Coords> rectangleCoords = getRectangleCoords(coords[i], coords[j]);
                    
                    if (!commonElementsInVectors(rectangleCoords, borderCoordsHashSet)) {
                        biggestSurfaceArea = surfaceArea;
                    }
                }
            }
        }
    }

    std::cout << "Biggest surface area: " << biggestSurfaceArea << '\n';

    return 0;
}


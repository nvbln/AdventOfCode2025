#include <iostream>
#include <vector>
#include <algorithm>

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

    long biggestSurfaceArea = -1;
    for (int i = 0; i < coords.size(); i++) {
        for (int j = 0; j < coords.size(); j++) {
            // Skip duplicates (i.e. 4,1 and 1,4) and self-calculations (i.e. 1,1).
            if (i > j) {
                long surfaceArea = getSurfaceAreaOfTwoCoords(coords[i], coords[j]);
                if (surfaceArea > biggestSurfaceArea) {
#ifdef DEBUG
                        std::cout << "Biggest surface area made up by: ";
                        std::cout << "{" << coords[i].x << ", " << coords[i].y << "} and {";
                        std::cout << coords[j].x << ", " << coords[j].y << "}\n";
                        std::cout << "Coords: " << i << " and " << j << '\n';
                        std::cout << "Surface area: " << surfaceArea << '\n';
                        std::cout << "Valid: " << isRectangleValid(coords, i, j) << '\n';
#endif
                    // Now we need to check if it is also completely made up of red/green tiles.
                    if (rectangleIsCompletelyWithinPolygon(coords, i, j)) {
                        biggestSurfaceArea = surfaceArea;
                    }
                }
            }
        }
    }

    std::cout << "Biggest surface area: " << biggestSurfaceArea << '\n';

    return 0;
}


#include <iostream>
#include <vector>

#include "functions.h"

int main() {
    std::string inputLine;

    std::vector<std::vector<char>> map;

    while(getline(std::cin, inputLine)) {
        if (inputLine.length() <= 0) {
            continue;
        }

        map.push_back(std::vector<char> (inputLine.begin(), inputLine.end())); 
    }

    // Initialise pathTrackedMap, set numbers to -1 for not traversed.
    std::vector<std::vector<long>> pathTrackedMap(map.size(), std::vector<long>(map[0].size(), -1));

    // Assuming that the starting position is in the first line.
    std::string firstLine(map[0].begin(), map[0].end());
    int j = firstLine.find("S");
    if (j == std::string::npos) {
        std::cout << "Error: no starting position found!";
        return 1;
    }

    long numSplit = beamTrace2(map, pathTrackedMap, 0, j);

#ifdef DEBUG
    // Print the map
    for (int i = 0; i < map.size(); i++) {
        std::string str(map[i].begin(), map[i].end());
        std::cout << str << '\n';
    }
#endif

    std::cout << "Number of splitters: " << numSplit << '\n';

    return 0;
}


#include <iostream>
#include <vector>
#include "functions.h"

void printMap(std::vector<std::vector<char>> paperMap) {
    for (int i = 0; i < paperMap.size(); i++) {
        for (int j = 0; j < paperMap[0].size(); j++) {
            std::cout << paperMap[i][j];
        }

        std::cout << '\n';
    }
}

int main() {
    std::string inputLine;

    std::vector<std::vector<char>> paperMap;

    int currentRollsOfPaper = 0;
    int totalRollsOfPaper = 0;

    int line = 0;
    while(getline(std::cin, inputLine)) {
        if (inputLine.length() <= 0) {
            continue;
        }

        paperMap.push_back(std::vector<char>(inputLine.begin(), inputLine.end())); 
    }

    // Iterate over the map.
    do {
        currentRollsOfPaper = 0;
        for (int i = 0; i < paperMap.size(); i++) {
            for (int j = 0; j < paperMap[0].size(); j++) {
                if (paperMap[i][j] == '@' && isAccessible(paperMap, i, j)) {
                    paperMap[i][j] = 'x';
                    currentRollsOfPaper++;
                }
            }
        }

#ifdef DEBUG
        printMap(paperMap);
#endif

        paperMap = removePaperFromMap(paperMap);

        totalRollsOfPaper += currentRollsOfPaper;
    } while (currentRollsOfPaper > 0);

#ifdef DEBUG
    printMap(paperMap);
#endif

    std::cout << "Rolls of paper: " << totalRollsOfPaper << ".\n";

    return 0;
}

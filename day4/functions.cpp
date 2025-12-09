#include "functions.h"

#include <vector>

bool isAccessible(std::vector<std::vector<char>> paperMap, int x, int y) {
    return numberOfPaper(paperMap, x-1, y-1) + numberOfPaper(paperMap, x-1, y)
         + numberOfPaper(paperMap, x-1, y+1) + numberOfPaper(paperMap, x, y-1)
         + numberOfPaper(paperMap, x, y+1) + numberOfPaper(paperMap, x+1, y-1)
         + numberOfPaper(paperMap, x+1, y) + numberOfPaper(paperMap, x+1, y+1)
         < 4;
}

int numberOfPaper(std::vector<std::vector<char>> paperMap, int x, int y) {
    if (x < 0 || y < 0 || x >= paperMap.size() || y >= paperMap[0].size()) {
        return 0;
    }

    char item = paperMap[x][y];

    if (item == '@' || item == 'x') {
        return 1;
    }

    return 0;
}

std::vector<std::vector<char>> removePaperFromMap(std::vector<std::vector<char>> paperMap) {
    for (int i = 0; i < paperMap.size(); i++) {
        for (int j = 0; j < paperMap[0].size(); j++) {
            if (paperMap[i][j] == 'x') {
                paperMap[i][j] = '.';
            }
        }
    }

    return paperMap;
}

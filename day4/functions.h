#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <vector>

bool isAccessible(std::vector<std::vector<char>>, int x, int y);

int numberOfPaper(std::vector<std::vector<char>>, int x, int y);

std::vector<std::vector<char>> removePaperFromMap(std::vector<std::vector<char>> paperMap);

#endif

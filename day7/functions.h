#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <iostream>
#include <vector>

int beamTrace(std::vector<std::vector<char>> &map, int startX, int startY);

long beamTrace2(std::vector<std::vector<char>> map, std::vector<std::vector<long>> &pathTraversedMap, int startX, int startY);

#endif

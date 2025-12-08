#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <iostream>
#include <vector>

struct Range {
    std::string start;
    std::string end;
};

std::vector<std::string> splitString(std::string str, char delimiter);

Range extractRangeFromString(std::string str, char delimiter);

bool isInvalidID(std::string id);

bool isInvalidID2(std::string id);

std::vector<std::string> splitStringIntoEqualParts(std::string, int length);

std::vector<int> getPatternsLengths(int length);

#endif

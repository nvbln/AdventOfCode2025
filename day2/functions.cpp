#include "functions.h"
#include <iostream>
#include <vector>

std::vector<std::string> splitString(std::string str, char delimiter) {
    std::vector<std::string> tokens;
    size_t posStart = 0;
    size_t posEnd = 0;
    
    while((posEnd = str.find(delimiter, posStart)) != std::string::npos) {
        tokens.push_back(str.substr(posStart, posEnd - posStart));
        posStart = posEnd + 1; 
    }

    tokens.push_back(str.substr(posStart));

    return tokens;
}
    
Range extractRangeFromString(std::string str, char delimiter) {
    size_t posMiddle = str.find(delimiter, 0);
    
    return {str.substr(0, posMiddle),
            str.substr(posMiddle + 1)};
}

bool isInvalidID(std::string id) {
    if (id.length() % 2 != 0) {
        return false;
    }

    if (id[0] == '0') {
        // Not an id at all, we count it as "valid" here,
        // because we do not keep track of valid IDs.
        return false;
    }

    std::string firstPart = id.substr(0, id.length() / 2);
    std::string secondPart = id.substr(id.length() / 2, std::string::npos);

    return firstPart == secondPart;
}

bool isInvalidID2(std::string id) {
    if (id.length() < 2) {
        // Pattern needs to be repeated at least twice.
        // So a lenth longer than 2 means that it is valid.
        return false;
    }

    if (id[0] == '0') {
        // Not an id at all, we count it as "valid" here,
        // because we do not keep track of valid IDs.
        return false;
    }

    std::vector<int> patternsLengths = getPatternsLengths(id.length());
    
    for (int length : patternsLengths) {
        std::vector<std::string> tokens 
                = splitStringIntoEqualParts(id, length);
        bool repeats = true;
        for (int i = 1; i < tokens.size(); i++) {
            if (tokens[0] != tokens[i]) {
                repeats = false;
                break;
            }
        }

        // Found a pattern that repeats, ID is invalid!
        if (repeats) {
            return true;
        }
    }

    return false;
}

std::vector<std::string> splitStringIntoEqualParts(std::string str, int length) {
    std::vector<std::string> tokens;

    for (int i = 0; (i + 1) * length <= str.length(); i++) {
        tokens.push_back(str.substr(i * length, length));
    }

    return tokens;
}

std::vector<int> getPatternsLengths(int length) {
    std::vector<int> wholeDivisions; 
    for (int i = 2; i <= length; i++) {
        if (length % i == 0) {
            wholeDivisions.push_back(i);
        } 
    }

    // Now convert it to number of patterns.
    for (int &wholeDivision : wholeDivisions) {
        wholeDivision = length / wholeDivision;
    }

    return wholeDivisions;
}

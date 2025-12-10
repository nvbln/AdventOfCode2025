#include <iostream>
#include <vector>
#include <algorithm>

#include "functions.h"

Range extractRangeFromString(std::string str) {
    std::string firstNumber = str.substr(0, str.find('-')); 
    std::string secondNumber = str.substr(str.find('-') + 1, std::string::npos); 
    return {std::stol(firstNumber), std::stol(secondNumber)};
}

bool isFreshIngredient(std::vector<Range> fresh_ranges, long id) {
    for (Range range : fresh_ranges) {
        if (id >= range.start && id <= range.end) {
            return true; 
        }
    } 

    return false;
}

long getNumberOfFreshIngredientIDs(std::vector<Range> fresh_ranges) {
    long currentPosition = 0;
    long numberOfFreshIngredientIDs = 0;
    sort(fresh_ranges.begin(), fresh_ranges.end());

    for (Range range : fresh_ranges) {
        if (currentPosition >= range.end) {
            continue;
        }

        if (currentPosition < range.start) {
            numberOfFreshIngredientIDs += (range.end - range.start) + 1;
        }

        if (currentPosition >= range.start) {
            numberOfFreshIngredientIDs += (range.end - currentPosition);
        }

        currentPosition = range.end;
    }

    return numberOfFreshIngredientIDs;
}

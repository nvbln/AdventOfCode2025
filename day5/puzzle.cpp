#include <iostream>
#include <vector>
#include "functions.h"

int main() {
    std::string inputLine;

    std::vector<Range> fresh_ranges;

    int freshIngredientCount = 0;

    bool processingRanges = true;
    while(getline(std::cin, inputLine)) {
        if (inputLine.length() < 0) {
            continue;
        }

        if (inputLine.length() == 0) {
            std::cout << "Number of fresh ingredient IDs: ";
            std::cout << getNumberOfFreshIngredientIDs(fresh_ranges);
            std::cout << ".\n";
            processingRanges = false;
            continue;
        }
        
        if (processingRanges) {
            fresh_ranges.push_back(extractRangeFromString(inputLine));
        } else {
            long id = std::stol(inputLine);
            if (isFreshIngredient(fresh_ranges, id)) {
                freshIngredientCount++;
            }
        }
    }

    std::cout << "Number of available fresh ingredients: " << freshIngredientCount << ".\n";
    
    return 0;
}

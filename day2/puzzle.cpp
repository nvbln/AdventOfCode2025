#include <iostream>
#include <vector>
#include "functions.h"

int main() {
    std::string inputString;
    getline(std::cin, inputString);

    std::vector<std::string> allRanges = splitString(inputString, ',');

    long totalSum = 0;

    for (int i = 0; i < allRanges.size(); i++) {
        Range range = extractRangeFromString(allRanges[i], '-');
#ifdef DEBUG
        std::cout << range.start << " - " << range.end << '\n';
#endif
        
        long start = std::stol(range.start);
        long end = std::stol(range.end);
        for (long j = start; j <= end; j++) {
            if (isInvalidID2(std::to_string(j))) {
                totalSum += j;
#ifdef DEBUG
                std::cout << "Invalid ID: " << j << '\n';
#endif
            }
        }
    }

    std::cout << "Total sum of invalid IDs: " << totalSum << '\n';
    
    return 0;
}

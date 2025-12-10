#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <iostream>
#include <vector>

struct Range {
    long start;
    long end;

    bool operator==(const Range& other) const {
        return start == other.start && end == other.end;
    }

    bool operator<(const Range& other) const {
        if (start == other.start) {
            return end > other.end;
        }
        return start < other.start;
    }

    bool operator>(const Range& other) const {
        if (start == other.start) {
            return end < other.end;
        }
        return start > other.start;
    }
};

Range extractRangeFromString(std::string str);

bool isFreshIngredient(std::vector<Range> fresh_ranges, long id);

long getNumberOfFreshIngredientIDs(std::vector<Range> fresh_ranges);

#endif

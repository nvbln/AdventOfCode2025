#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include "functions.h"

TEST_CASE("When given a string with delimiter, split the string") {
    std::string inputString = "123-321,456-654,1-1,1-1111111";
    std::vector<std::string> expected = {"123-321", "456-654", "1-1", "1-1111111"};

    std::vector<std::string> result = splitString(inputString, ',');
    CHECK(result == expected);
}

TEST_CASE("Extracts range from string") {
    std::string inputString = "123-321";
    Range expected = {"123", "321"};
    
    Range result = extractRangeFromString(inputString, '-');
    
    CHECK(result.start == expected.start);
    CHECK(result.end == expected.end);
}

TEST_CASE("IDs are valid (they do not repeat)") {
    CHECK(!isInvalidID("1"));
    CHECK(!isInvalidID("111"));
    CHECK(!isInvalidID("123"));
    CHECK(!isInvalidID("0101"));
}

TEST_CASE("IDs are invalid (they repeat)") {
    CHECK(isInvalidID("11"));
    CHECK(isInvalidID("1010"));
    CHECK(isInvalidID("1188511885"));
    CHECK(isInvalidID("446446"));
}

// Small helper function for test
template <typename T>
bool unordered_equal(const std::vector<T>& a, const std::vector<T>& b) {
    return std::is_permutation(a.begin(), a.end(), b.begin());
}

TEST_CASE("Give all the possible number of patterns back") {
    CHECK(unordered_equal(getPatternsLengths(1), std::vector<int>{}));
    CHECK(unordered_equal(getPatternsLengths(9), std::vector<int>{1, 3}));
    CHECK(unordered_equal(getPatternsLengths(10), std::vector<int>{1, 2, 5}));
    CHECK(unordered_equal(getPatternsLengths(13), std::vector<int>{1}));
}

TEST_CASE("Split the string into equal parts") {
    CHECK(unordered_equal(splitStringIntoEqualParts("123456789", 3),
          std::vector<std::string>{"123", "456", "789"}));
    CHECK(unordered_equal(splitStringIntoEqualParts("123", 1),
          std::vector<std::string>{"1", "2", "3"}));
    CHECK(unordered_equal(splitStringIntoEqualParts("123", 3),
          std::vector<std::string>{"123"}));
}

TEST_CASE("Repeating patterns indicate invalid IDs") {
    CHECK(isInvalidID2("123123"));
    CHECK(isInvalidID2("123123123"));
    CHECK(isInvalidID2("1111111"));
}

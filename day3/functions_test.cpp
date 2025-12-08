#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include "functions.h"

TEST_CASE("Transforms string of numbers into vector of numbers") {
    CHECK(convertNumberStringToNumberVector("123456789") 
            == std::vector<int>{1, 2, 3, 4, 5, 6, 7, 8, 9});
    CHECK(convertNumberStringToNumberVector("1") 
            == std::vector<int>{1});
}

TEST_CASE("Convert two numbers to one") {
    CHECK(convertTwoNumbersToOne(1, 1) == 11);
    CHECK(convertTwoNumbersToOne(5, 1) == 51);
}

TEST_CASE("Get the highest number from the bank - part 1") {
    CHECK(extractHighestNumberFromBank(std::vector<int>{1, 1, 1, 8, 9}, 2) == 89);
    CHECK(extractHighestNumberFromBank(std::vector<int>{8, 9, 1, 1, 1}, 2) == 91);
    CHECK(extractHighestNumberFromBank(std::vector<int>{8, 2, 1, 1, 1}, 2) == 82);
}

TEST_CASE("Get the highest number from the bank - part 2") {
    CHECK(extractHighestNumberFromBank(std::vector<int>{1, 1, 1, 8, 9}, 1) == 9);
    CHECK(extractHighestNumberFromBank(std::vector<int>{8, 9, 1, 1, 1}, 5) == 89111);
    CHECK(extractHighestNumberFromBank(std::vector<int>{8, 2, 1, 1, 1}, 3) == 821);
}

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include "functions.h"

TEST_CASE("Paper is accessible if there are less than four other papers") {
    std::vector<std::vector<char>> map = {
            std::vector<char>({'.', '.', '.'}),
            std::vector<char>({'.', '.', '.'}),
            std::vector<char>({'.', '.', '.'})
    };

    CHECK(isAccessible(map, 1, 1));

    map = {
            std::vector<char>({'@', '.', '@'}),
            std::vector<char>({'.', '.', '.'}),
            std::vector<char>({'@', '.', '@'})
    };

    CHECK(!isAccessible(map, 1, 1));

    map = {
            std::vector<char>({'.', '.', '@'}),
            std::vector<char>({'.', '@', '.'}),
            std::vector<char>({'@', '.', '@'})
    };

    CHECK(isAccessible(map, 1, 1));

    map = {
            std::vector<char>({'.', '.', '@'}),
            std::vector<char>({'.', '.', '.'}),
            std::vector<char>({'@', '.', '@'})
    };

    CHECK(isAccessible(map, 1, 1));

    map = {
            std::vector<char>({'@', '@', '@'}),
            std::vector<char>({'@', '@', '@'}),
            std::vector<char>({'@', '@', '@'})
    };

    CHECK(!isAccessible(map, 1, 1));

    // Outside of the map counts as no paper.
    map = {
            std::vector<char>({'@', '.', '@'}),
            std::vector<char>({'.', '.', '@'}),
            std::vector<char>({'@', '@', '@'})
    };

    CHECK(isAccessible(map, 0, 0));
}

TEST_CASE("Removes paper marked for deletion from the map") {
    std::vector<std::vector<char>> map = {
            std::vector<char>({'x', '.', 'x'}),
            std::vector<char>({'@', '@', 'x'}),
            std::vector<char>({'.', '.', 'x'})
    };

    std::vector<std::vector<char>> expectedMap = {
            std::vector<char>({'.', '.', '.'}),
            std::vector<char>({'@', '@', '.'}),
            std::vector<char>({'.', '.', '.'})
    };

    CHECK(removePaperFromMap(map) == expectedMap);
}

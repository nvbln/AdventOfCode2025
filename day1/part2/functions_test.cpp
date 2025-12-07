#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include "functions.h"

TEST_CASE("When R100, dial hits zero once") {
    DialState s = turnDial(50, 'R', 100);

    CHECK(s.timesHitZero == 1);
    CHECK(s.endNumber == 50);
}

TEST_CASE("When L100, dial hits zero once") {
    DialState s = turnDial(50, 'L', 100);

    CHECK(s.timesHitZero == 1);
    CHECK(s.endNumber == 50);
}

TEST_CASE("When dial goes to 100, it goes to 0") {
    DialState s = turnDial(50, 'R', 50);

    CHECK(s.timesHitZero == 0);
    CHECK(s.endNumber == 0);
}

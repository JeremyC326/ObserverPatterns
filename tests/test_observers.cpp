#include <catch2/catch_all.hpp>
#include "StatsObserver.hpp"
#include "LoggingObserver.hpp"

TEST_CASE("StatsObserver computes min/max/count/last accurately") {
    StatsObserver s;
    s.update(5);
    s.update(0);
    s.update(7);

    REQUIRE(s.count() == 3);
    REQUIRE(s.min() == 0);
    REQUIRE(s.max() == 7);
    REQUIRE(s.last() == 7);
}

TEST_CASE("LoggingObserver records history in order") {
    LoggingObserver l;
    l.update(3);
    l.update(3);
    l.update(-10);

    REQUIRE(l.history().size() == 3);
    REQUIRE(l.history()[0] == 3);
    REQUIRE(l.history()[1] == 3);
    REQUIRE(l.history()[2] == -10);
}
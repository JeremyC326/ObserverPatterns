#define CATCH_CONFIG_MAIN
#include <catch2/catch_all.hpp>
#include "IntSubject.hpp"
#include "LoggingObserver.hpp"
#include "StatsObserver.hpp"

TEST_CASE("Subject attaches, notifies, detaches observers") {
    auto subject = std::make_shared<IntSubject>();
    auto log1 = std::make_shared<LoggingObserver>();
    auto stats = std::make_shared<StatsObserver>();

    subject->attach(log1);
    subject->attach(stats);

    subject->setValue(42);
    subject->setValue(100);

    REQUIRE(log1->history().size() == 2);
    REQUIRE(log1->history()[0] == 42);
    REQUIRE(log1->history()[1] == 100);

    REQUIRE(stats->count() == 2);
    REQUIRE(stats->min() == 42);
    REQUIRE(stats->max() == 100);
    REQUIRE(stats->last() == 100);

    // Detach and ensure no further updates
    subject->detach(log1);
    subject->setValue(-1);

    REQUIRE(log1->history().size() == 2); // unchanged
    REQUIRE(stats->count() == 3);
    REQUIRE(stats->last() == -1);
}

TEST_CASE("Subject avoids duplicate attachments") {
    auto subject = std::make_shared<IntSubject>();
    auto log = std::make_shared<LoggingObserver>();

    subject->attach(log);
    subject->attach(log); // duplicate should be ignored

    subject->setValue(1);
    subject->setValue(2);

    REQUIRE(log->history().size() == 2);
}
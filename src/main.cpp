#include "IntSubject.hpp"
#include "LoggingObserver.hpp"
#include "StatsObserver.hpp"
#include <iostream>
#include <memory>

int main() {
    auto subject = std::make_shared<IntSubject>();
    auto logObs  = std::make_shared<LoggingObserver>();
    auto stats   = std::make_shared<StatsObserver>();

    subject->attach(logObs);
    subject->attach(stats);

    subject->setValue(5);
    subject->setValue(10);
    subject->setValue(-2);

    std::cout << "Stats: count=" << stats->count()
              << " min=" << stats->min()
              << " max=" << stats->max()
              << " last=" << stats->last() << "\n";

    std::cout << "History:";
    for (int v : logObs->history()) std::cout << " " << v;
    std::cout << "\n";

    return 0;
}
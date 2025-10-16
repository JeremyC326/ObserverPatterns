#pragma once
#include "Observer.hpp"
#include <limits>

class StatsObserver : public Observer {
public:
    void update(int newValue) override{
        last_ = newValue;
        ++count_;
        if (newValue < min_) min_ = newValue;
        if (newValue > max_) max_ = newValue;
    }

    int count() const { return count_; }
    int last() const { return last_; }
    int min() const { return count_ == 0 ? 0 : min_; }
    int max() const { return count_ == 0 ? 0 : max_; }

private:
    int count_ = 0;
    int last_ = 0;
    int min_ = std::numeric_limits<int>::max();
    int max_ = std::numeric_limits<int>::min();
};
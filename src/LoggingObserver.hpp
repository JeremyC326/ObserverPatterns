#pragma once
#include "Observer.hpp"
#include <vector>

class LoggingObserver : public Observer {
public:
    void update(int newValue) override {
        history_.push_back(newValue);
    }
    const std::vector<int>& history() const { return history_; }
private:
    std::vector<int> history_;
};
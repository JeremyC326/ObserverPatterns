#pragma once
#include <memory>
#include <vector>
#include <algorithm>

class Observer;

class Subject {
public:
    virtual ~Subject() = default;

    virtual void attach(std::shared_ptr<Observer> obs) = 0;
    virtual void detach(std::shared_ptr<Observer> obs) = 0;

protected:
    virtual void notify(int newValue) = 0;
};
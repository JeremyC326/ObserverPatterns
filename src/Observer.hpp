#pragma once
#include <memory>

class Subject;

class Observer {
public:
    virtual ~Observer() = default;

    virtual void update(int newValue) = 0;
};
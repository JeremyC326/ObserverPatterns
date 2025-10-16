#pragma once
#include "Subject.hpp"
#include "Observer.hpp"
#include <vector>
#include <memory>

class IntSubject : public Subject {
public:
    IntSubject() = default;

    void attach(std::shared_ptr<Observer> obs) override;
    void detach(std::shared_ptr<Observer> obs) override;

    void setValue(int v);
    int getValue() const { return value_; }

protected:
    void notify(int newValue) override;

private:
    int value_{0};
    std::vector<std::weak_ptr<Observer>> observers_;
    void compact();
};
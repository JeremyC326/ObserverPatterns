#include "IntSubject.hpp"
#include <algorithm>

void IntSubject:: attach(std::shared_ptr<Observer> obs) {
    for (auto &w: observers_) {
        if (auto s = w.lock()) {
            if (s.get() == obs.get()) return;
        }
    }
    observers_.push_back(obs);
    compact();
}

void IntSubject::detach(std::shared_ptr<Observer> obs) {
    observers_.erase(
        std::remove_if(observers_.begin(), observers_.end(),
            [&](const std::weak_ptr<Observer>&w){
                auto s = w.lock();
                return !s || s.get() == obs.get();
            }),
            observers_.end()
    );
}

void IntSubject:: setValue(int v) {
    if (v == value_) return;
    value_ = v;
    notify(value_);
}

void IntSubject::notify(int newValue) {
    for (auto it = observers_.begin(); it != observers_.end();){
        if (auto s = it->lock()) {
            s->update(newValue);
            ++it;
        } else {
            it = observers_.erase(it);
        }
    }
}

void IntSubject:: compact() {
    observers_.erase(
        std::remove_if(observers_.begin(), observers_.end(),
            [](const std::weak_ptr<Observer>& w){ return w.expired(); }),
        observers_.end()
    );
}
#pragma once
#include <memory>
class Observable;
class Observer {
public:
  
    Observer();
    virtual ~Observer();
    virtual void update(Observable* source) = 0;
    void detach(const Observable& observable);
    Observer(const Observer&) = delete;
    Observer& operator=(const Observer&) = delete;
};


using ObserverPtr = std::shared_ptr<Observer>;
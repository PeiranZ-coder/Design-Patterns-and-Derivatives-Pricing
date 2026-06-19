#pragma once

#include <set>
#include <memory>

// Forward declaration
class Observer;

// Observable 
class Observable {
public:
    Observable();
    virtual ~Observable();

    void registerObserver(Observer* observer);

    void unregisterObserver(Observer* observer);

    void notifyObservers();

protected:
    typedef std::set<Observer*> ObserverSet;
    ObserverSet observers_;
}; 
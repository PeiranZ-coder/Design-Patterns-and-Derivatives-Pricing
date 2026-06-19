#include "Observable.h"
#include "Observer.h"

Observable::Observable() {
}

Observable::~Observable() {
    
    for (auto observer : observers_) {
        observer->detach(*this);
    }
}

void Observable::registerObserver(Observer* observer) {
    observers_.insert(observer);
}

void Observable::unregisterObserver(Observer* observer) {
    observers_.erase(observer);
}

void Observable::notifyObservers() {
  
    ObserverSet observersCopy = observers_;
    for (auto observer : observersCopy) {
        observer->update(this);
    }
} 
#include "TreeObservable.h"

// Default constructor - initializes option price to 0.0
TreeObservable::TreeObservable() : optionPrice(0.0) {
}

// Virtual destructor - ensures proper cleanup for derived classes
TreeObservable::~TreeObservable() {
}

double TreeObservable::CalculatePrice() {

    optionPrice = GetPrice();

    notifyObservers();

    // Return the current option price
    return optionPrice;
}
#pragma once
//TreeObservable.h
#include "Observable.h"
#include "PayOff.h"
#include <string>

// TreeObservable class - Abstract base class that inherits from both:
class TreeObservable : public Observable, public PayOff {
public:
    TreeObservable();
    virtual ~TreeObservable();

    // Calculate the option price  all observers
    double CalculatePrice();


    // Returns Current option price
    virtual double GetPrice() const override = 0;

    // Returns String identifier for the option
    virtual std::string GetID() const override = 0;

protected:
    double optionPrice;  // Stores the calculated option price
};
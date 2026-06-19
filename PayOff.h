#pragma once
// PayOff.h 

#include <string>


class PayOff {
public:
    PayOff() = default;
    virtual ~PayOff() = default;

    virtual double GetPrice() const = 0;

    virtual std::string GetID() const = 0;

    PayOff(const PayOff&) = delete;
    PayOff& operator=(const PayOff&) = delete;
};
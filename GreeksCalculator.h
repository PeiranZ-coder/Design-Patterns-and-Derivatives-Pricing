#pragma once

#include <string>
#include <memory>
#include <map>
#include "PayOff.h"

class GreeksCalculator {
public:

    GreeksCalculator(double h = 0.01);
    virtual ~GreeksCalculator();

    double CalculateDelta(const PayOff& option, double S0);

    double CalculateGamma(const PayOff& option, double S0);

    double CalculateTheta(const PayOff& option, double T);

    double CalculateVega(const PayOff& option, double sigma);

    double CalculateRho(const PayOff& option, double r);

    std::map<std::string, double> CalculateAllGreeks(const PayOff& option, double S0, double T, double sigma, double r);

    std::unique_ptr<PayOff> CloneWithModifiedS0(const PayOff& option, double newS0);
    std::unique_ptr<PayOff> CloneWithModifiedT(const PayOff& option, double newT);
    std::unique_ptr<PayOff> CloneWithModifiedSigma(const PayOff& option, double newSigma);
    std::unique_ptr<PayOff> CloneWithModifiedR(const PayOff& option, double newR);

private:
    double h; ///< Step size for finite difference calculations
}; 
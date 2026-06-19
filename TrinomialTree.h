//TrinomialTree.h
#pragma once

#include <vector>
#include <string>
#include <cmath>

class TrinomialTree {
public:
    // Constructor with all necessary financial parameters
    TrinomialTree(double S0, double K, double r, double sigma, double T, int steps, std::string optionType);
    // Virtual destructor for potential derived classes
    virtual ~TrinomialTree();
    // Build the trinomial tree and calculate option price
    void BuildTree();
    // Modified to be non-const because it modifies object state by calling BuildTree
    double GetThePrice();
    // Get the calculated option price (const method, read-only)
    double GetOptionPrice() const { return optionPrice; }

protected:
    // Parameters
    double S0;        // Initial stock price
    double K;         // Strike price
    double r;         // Risk-free interest rate
    double sigma;     // Volatility
    double T;         // Time to maturity (in years)
    int steps;        // Number of time steps in the tree
    std::string optionType; // Option type: "Call" or "Put"

    // Tree node structure
    std::vector<std::vector<double>> stockPrices;  // Stores stock prices at each node
    std::vector<std::vector<double>> optionValues; // Stores option values at each node

    // Tree parameters
    double dt;        // Time step size (T/steps)
    double u;         // Up movement factor
    double m;         // Middle (no change) factor
    double d;         // Down movement factor
    double pu;        // Probability of up movement
    double pm;        // Probability of middle movement
    double pd;        // Probability of down movement
    double discount;  // Discount factor for present value calculation

    double optionPrice; // The calculated option price
};
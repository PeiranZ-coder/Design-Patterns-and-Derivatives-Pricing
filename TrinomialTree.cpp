// TrinomialTree.cpp
#include "TrinomialTree.h"
#include <algorithm>
#include <iostream>

// Constructor implementation
TrinomialTree::TrinomialTree(double S0, double K, double r, double sigma, double T, int steps, std::string optionType)
    : S0(S0), K(K), r(r), sigma(sigma), T(T), steps(steps), optionType(optionType), optionPrice(0.0) {
    // Initialize trinomial tree parameters
    dt = T / steps;  // Time step size
    u = exp(sigma * sqrt(2.0 * dt));  // Up movement factor
    d = 1.0 / u;     // Down movement factor
    m = 1.0;         // Middle (no change) factor

    // Calculate transition probabilities
    double p = 0.5 * (exp(r * dt) - exp(-sigma * sqrt(dt / 2.0))) /
        (exp(sigma * sqrt(dt / 2.0)) - exp(-sigma * sqrt(dt / 2.0)));
    pu = p * p;      // Probability of up-up movement
    pd = (1 - p) * (1 - p);  // Probability of down-down movement
    pm = 1 - pu - pd; // Probability of staying in the middle

    // Discount factor for present value calculation
    discount = exp(-r * dt);

    // Initialize price and value matrices
    stockPrices.resize(steps + 1);    // Matrix for stock prices at each node
    optionValues.resize(steps + 1);   // Matrix for option values at each node

    for (int i = 0; i <= steps; i++) {
        int nodes = 2 * i + 1; // Number of nodes at each level (grows by 2 each step)
        stockPrices[i].resize(nodes);
        optionValues[i].resize(nodes);
    }
}

// Destructor
TrinomialTree::~TrinomialTree() {
}

// Build the trinomial tree and calculate option price
void TrinomialTree::BuildTree() {
    // Build stock price tree
    stockPrices[0][0] = S0;  // Initialize root node with current stock price

    // Forward induction to build stock price tree
    for (int i = 0; i < steps; i++) {
        for (int j = 0; j < 2 * i + 1; j++) {
            // Calculate next level's nodes from current node
            stockPrices[i + 1][j] = stockPrices[i][j / 2] * d;      // Down movement
            stockPrices[i + 1][j + 1] = stockPrices[i][j / 2] * m;  // Middle 
            stockPrices[i + 1][j + 2] = stockPrices[i][j / 2] * u;  // Up movement
            j++; // Skip the nodes we just filled
        }
    }

    // Calculate option values at expiration (terminal nodes)
    int lastStep = steps;
    for (int j = 0; j < 2 * lastStep + 1; j++) {
        if (optionType == "Call") {
            // Call option payoff: max(0, S-K)
            optionValues[lastStep][j] = std::max(0.0, stockPrices[lastStep][j] - K);
        }
        else if (optionType == "Put") {
            // Put option payoff: max(0, K-S)
            optionValues[lastStep][j] = std::max(0.0, K - stockPrices[lastStep][j]);
        }
    }

    // Backward induction to calculate option values
    for (int i = steps - 1; i >= 0; i--) {
        for (int j = 0; j < 2 * i + 1; j++) {
            // Calculate continuation value (discounted expected value)
            double holdValue = discount * (pu * optionValues[i + 1][j + 2] +
                pm * optionValues[i + 1][j + 1] +
                pd * optionValues[i + 1][j]);

            // Calculate exercise value (immediate payoff)
            double exerciseValue = 0.0;
            if (optionType == "Call") {
                exerciseValue = std::max(0.0, stockPrices[i][j] - K);
            }
            else if (optionType == "Put") {
                exerciseValue = std::max(0.0, K - stockPrices[i][j]);
            }

            // For American options, take the maximum of hold and exercise values
            optionValues[i][j] = std::max(holdValue, exerciseValue);
        }
    }

    // Update the final option price (root node value)
    optionPrice = optionValues[0][0];
}

// Getter function for the calculated option price
double TrinomialTree::GetThePrice() {
    BuildTree();  // Ensure the tree is built
    return optionPrice;
}
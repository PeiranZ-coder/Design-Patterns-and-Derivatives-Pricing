#pragma once
// RandomTree.h 

#include <vector>
#include <string>
#include "Random.h"

// Base class for random tree option pricing
class RandomTree {
public:
    // parameters
    RandomTree(double S0, double K, double r, double sigma, double T,
        int steps, std::string optionType, int numPaths = 1000);

    virtual ~RandomTree();

    // Pure virtual function to build the random tree
    virtual void BuildTree() = 0;

    // Calculates and returns the option price
    virtual double GetThePrice() = 0;

    // Returns the calculated option price (const method)
    double GetOptionPrice() const { return optionPrice; }

protected:
    // parameters
    double S0;       
    double K;         
    double r;         
    double sigma;     
    double T;         
    int steps;        
    std::string optionType; 

    // Calculated values
    double dt;        // Time step size (T/steps)
    double discount;  // Discount factor for present value

    double optionPrice; // Calculated option price
    int numPaths;     // Number of Monte Carlo paths
};

// High estimator random tree implementation--upper bound
class RandomHighTree : public RandomTree {
public:
    // Constructor with same parameters as base class
    RandomHighTree(double S0, double K, double r, double sigma,
        double T, int steps, std::string optionType,
        int numPaths = 1000);
    ~RandomHighTree();

    // random tree structure
    void BuildTree() override;

    // Calculates option price using high estimator method
    double GetThePrice() override;

private:
    std::vector<std::vector<double>> paths;       // Simulated price paths
    std::vector<std::vector<double>> optionValues; // Option values at each node
};

// Low estimator random tree implementation-- lower bound  
class RandomLowTree : public RandomTree {
public:
    // Constructor with same parameters as base class
    RandomLowTree(double S0, double K, double r, double sigma,
        double T, int steps, std::string optionType,
        int numPaths = 1000);
    ~RandomLowTree();

    // Builds the random tree structure
    void BuildTree() override;

    // Calculates option price using low estimator method
    double GetThePrice() override;

private:
    std::vector<std::vector<double>> paths;       // Simulated price paths
    std::vector<std::vector<double>> optionValues; // Option values at each node
};
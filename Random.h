#pragma once
// Random.h

#include <cmath>
#include <random>
#include <ctime>

// Random number generator class
class Random {
private:
   // (defined in corresponding .cpp file)
    static std::mt19937 generator;           
    static std::normal_distribution<double> normal; 
    static bool initialized;               

public:
    // Initializes the random number generator
    static void Initialize() {
        if (!initialized) {
            generator.seed(static_cast<unsigned int>(time(nullptr)));
            initialized = true;
        }
    }

    // Generates a random number from standard normal distribution
    // Returns: N(0,1) distributed random number
    static double GetNormal() {
        Initialize(); 
        return normal(generator);
    }

    // Generates next price using Geometric Brownian Motion (GBM) model
    static double GetGBMNextPrice(double currentPrice, double r, double sigma, double dt) {
        double drift = (r - 0.5 * sigma * sigma) * dt;         // Deterministic drift component.dt: Time step, currentPrice: Current asset price
    // r: Risk-free interest rate, sigma: Volatility
        double diffusion = sigma * sqrt(dt) * GetNormal();     
        return currentPrice * exp(drift + diffusion);         
    }
};


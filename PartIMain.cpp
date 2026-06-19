#include <iostream>
#include <vector>
#include <memory>
#include <ctime>
#include <iomanip>
#include "TrinomialTree.h"
#include "RandomTree.h"
#include "Random.h"

#ifdef PARTI_PROGRAM

int partI_main() {
    // Initialize random number generators
    srand(static_cast<unsigned int>(time(nullptr)));
    Random::Initialize();  

    // Fixed financial parameters
    const double T = 1.0;
    const double S0 = 50.0;
    const double K = 50.0;
    const double r = 0.05;
    const double delta = 0.08;
    const double sigma = 0.3;

    // Adjust risk-free rate for dividends
    const double r_adjusted = r - delta;

    // Exercise opportunities setup:
    // m = {0, T/4, T/2, 3T/4, T} (5 time points)
    const int steps = 4;

    // Simulation parameters
    const int numRuns = 100;
    const int numPaths = 1000;

    //tinomial Tree Method 

        // Calculate American Call option price
    TrinomialTree callTree(S0, K, r_adjusted, sigma, T, steps, "Call");
    const double callPrice = callTree.GetThePrice();

    // Calculate American Put option price
    TrinomialTree putTree(S0, K, r_adjusted, sigma, T, steps, "Put");
    const double putPrice = putTree.GetThePrice();

    std::cout << "BinomialTree Call Price: " << std::fixed << std::setprecision(2)
        << callPrice << std::endl;
    std::cout << "BinomialTree Put Price: " << std::fixed << std::setprecision(2)
        << putPrice << std::endl << std::endl;

    // Part II: Random Tree Methods (High and Low Estimators)   

    double highCallSum = 0.0;
    double lowCallSum = 0.0;
    double highPutSum = 0.0;
    double lowPutSum = 0.0;

    // Run simulations multiple times for stable averages
    for (int i = 0; i < numRuns; i++) {

        RandomHighTree highCallTree(S0, K, r_adjusted, sigma, T, steps, "Call", numPaths);
        RandomLowTree lowCallTree(S0, K, r_adjusted, sigma, T, steps, "Call", numPaths);

        highCallSum += highCallTree.GetThePrice();
        lowCallSum += lowCallTree.GetThePrice();

        // American Put pricing
        RandomHighTree highPutTree(S0, K, r_adjusted, sigma, T, steps, "Put", numPaths);
        RandomLowTree lowPutTree(S0, K, r_adjusted, sigma, T, steps, "Put", numPaths);

        highPutSum += highPutTree.GetThePrice();
        lowPutSum += lowPutTree.GetThePrice();
    }

    // Calculate final averages
    const double highCallAvg = highCallSum / numRuns;
    const double lowCallAvg = lowCallSum / numRuns;
    const double highPutAvg = highPutSum / numRuns;
    const double lowPutAvg = lowPutSum / numRuns;

    // Output results
    std::cout << "RandomHighTree (n=" << numRuns << " averages):" << std::endl;
    std::cout << "- Call Price (High Estimator): " << std::fixed << std::setprecision(2)
        << highCallAvg << std::endl;
    std::cout << "- Put Price (High Estimator): " << std::fixed << std::setprecision(2)
        << highPutAvg << std::endl << std::endl;

    std::cout << "RandomLowTree (n=" << numRuns << " averages):" << std::endl;
    std::cout << "- Call Price (Low Estimator): " << std::fixed << std::setprecision(2)
        << lowCallAvg << std::endl;
    std::cout << "- Put Price (Low Estimator): " << std::fixed << std::setprecision(2)
        << lowPutAvg << std::endl;

    return 0;
}

#endif
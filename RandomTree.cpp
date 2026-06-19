#include "RandomTree.h"
#include <algorithm>
#include <iostream>
#include <thread>
#include <vector>
#include <future>

// RandomTree base class implementation
RandomTree::RandomTree(double S0, double K, double r, double sigma,
    double T, int steps, std::string optionType, int numPaths)
    : S0(S0), K(K), r(r), sigma(sigma), T(T), steps(steps),
    optionType(optionType), optionPrice(0.0), numPaths(numPaths) {
    // Calculate time step size and discount factor
    dt = T / steps;
    discount = exp(-r * dt);
}

RandomTree::~RandomTree() {
    // Base destructor - no special cleanup needed
}

// RandomHighTree implementation (Upper bound estimator)
RandomHighTree::RandomHighTree(double S0, double K, double r, double sigma,
    double T, int steps, std::string optionType, int numPaths)
    : RandomTree(S0, K, r, sigma, T, steps, optionType, numPaths) {
    // Initialize path and option value storage
    paths.resize(numPaths);
    optionValues.resize(numPaths);

    for (int i = 0; i < numPaths; i++) {
        paths[i].resize(steps + 1);       // +1 for initial price
        optionValues[i].resize(steps + 1); // +1 for terminal payoff
    }
}

RandomHighTree::~RandomHighTree() {
    // Destructor - vectors will clean themselves up
}

// Worker function for parallel path generation
void buildPathsWorker(int startIdx, int endIdx, double S0, double r,
    double sigma, double dt, int steps,
    std::vector<std::vector<double>>& paths) {
    // Generate GBM paths for assigned range
    for (int i = startIdx; i < endIdx; i++) {
        paths[i][0] = S0; // Set initial price
        for (int j = 0; j < steps; j++) {
            // Generate next price using Geometric Brownian Motion
            paths[i][j + 1] = Random::GetGBMNextPrice(paths[i][j], r, sigma, dt);
        }
    }
}

// Worker function for terminal payoff calculation
void calculatePayoffWorker(int startIdx, int endIdx,
    const std::vector<std::vector<double>>& paths,
    std::vector<std::vector<double>>& optionValues,
    double K, int steps, const std::string& optionType) {
    // Calculate terminal payoff for assigned paths
    for (int i = startIdx; i < endIdx; i++) {
        if (optionType == "Call") {
            optionValues[i][steps] = std::max(0.0, paths[i][steps] - K);
        }
        else if (optionType == "Put") {
            optionValues[i][steps] = std::max(0.0, K - paths[i][steps]);
        }
    }
}

void RandomHighTree::BuildTree() {
    // Determine optimal thread usage
    const int maxThreads = std::thread::hardware_concurrency();
    const int threadsToUse = std::min(maxThreads, numPaths);
    const int pathsPerThread = numPaths / threadsToUse;

    // Parallel path generation
    std::vector<std::thread> threads;

    // Initialize all starting prices
    for (int i = 0; i < numPaths; i++) {
        paths[i][0] = S0;
    }

    // Launch worker threads for path generation
    for (int t = 0; t < threadsToUse; t++) {
        int startIdx = t * pathsPerThread;
        int endIdx = (t == threadsToUse - 1) ? numPaths : (t + 1) * pathsPerThread;

        threads.emplace_back(buildPathsWorker, startIdx, endIdx, S0, r,
            sigma, dt, steps, std::ref(paths));
    }

    // Wait for all threads to complete
    for (auto& thread : threads) {
        thread.join();
    }
    threads.clear();

    // Parallel terminal payoff calculation
    for (int t = 0; t < threadsToUse; t++) {
        int startIdx = t * pathsPerThread;
        int endIdx = (t == threadsToUse - 1) ? numPaths : (t + 1) * pathsPerThread;

        threads.emplace_back(calculatePayoffWorker, startIdx, endIdx,
            std::ref(paths), std::ref(optionValues),
            K, steps, std::ref(optionType));
    }

    // Wait for payoff calculations to complete
    for (auto& thread : threads) {
        thread.join();
    }

    // Backward induction - High estimator method
    for (int j = steps - 1; j >= 0; j--) {
        for (int i = 0; i < numPaths; i++) {
            // Calculate immediate exercise value
            double exerciseValue = 0.0;
            if (optionType == "Call") {
                exerciseValue = std::max(0.0, paths[i][j] - K);
            }
            else if (optionType == "Put") {
                exerciseValue = std::max(0.0, K - paths[i][j]);
            }

            // Calculate continuation value (discounted next step)
            double continuationValue = optionValues[i][j + 1] * discount;

            // High estimator: take max of exercise and continuation
            optionValues[i][j] = std::max(exerciseValue, continuationValue);
        }
    }

    // Calculate final option price as average of all path values
    double sum = 0.0;
    for (int i = 0; i < numPaths; i++) {
        sum += optionValues[i][0];
    }
    optionPrice = sum / numPaths;
}

double RandomHighTree::GetThePrice() {
    BuildTree(); // Ensure tree is built
    return optionPrice;
}

// RandomLowTree implementation (Lower bound estimator)
RandomLowTree::RandomLowTree(double S0, double K, double r, double sigma,
    double T, int steps, std::string optionType, int numPaths)
    : RandomTree(S0, K, r, sigma, T, steps, optionType, numPaths) {
    // Initialize path and option value storage
    paths.resize(numPaths);
    optionValues.resize(numPaths);

    for (int i = 0; i < numPaths; i++) {
        paths[i].resize(steps + 1);
        optionValues[i].resize(steps + 1);
    }
}

RandomLowTree::~RandomLowTree() {
    // Destructor - vectors will clean themselves up
}

// Improved exercise boundary calculation
double calculateExerciseBoundary(const std::vector<std::vector<double>>& paths,
    const std::vector<std::vector<double>>& optionValues,
    int timeStep, double K, const std::string& optionType) {
    // Collect data points for boundary estimation
    std::vector<double> stockPrices;
    std::vector<bool> exerciseDecisions;

    for (size_t i = 0; i < paths.size(); i++) {
        double exerciseValue = 0.0;
        if (optionType == "Call") {
            exerciseValue = std::max(0.0, paths[i][timeStep] - K);
        }
        else if (optionType == "Put") {
            exerciseValue = std::max(0.0, K - paths[i][timeStep]);
        }

        // Only consider in-the-money paths
        if (exerciseValue > 0) {
            stockPrices.push_back(paths[i][timeStep]);
            // Decision based on immediate exercise vs continuation
            exerciseDecisions.push_back(exerciseValue > optionValues[i][timeStep]);
        }
    }

    // Fallback if no valid data points
    if (stockPrices.empty()) {
        return optionType == "Call" ? K : K;
    }

    // Calculate boundary as average of exercise points
    double sum = 0.0;
    int count = 0;
    for (size_t i = 0; i < stockPrices.size(); i++) {
        if (exerciseDecisions[i]) {
            sum += stockPrices[i];
            count++;
        }
    }

    // Fallback if no exercise decisions
    if (count == 0) {
        return optionType == "Call" ? K : K;
    }

    return sum / count;
}

void RandomLowTree::BuildTree() {
    // Same parallel path generation as HighTree
    const int maxThreads = std::thread::hardware_concurrency();
    const int threadsToUse = std::min(maxThreads, numPaths);
    const int pathsPerThread = numPaths / threadsToUse;

    std::vector<std::thread> threads;

    for (int i = 0; i < numPaths; i++) {
        paths[i][0] = S0;
    }

    for (int t = 0; t < threadsToUse; t++) {
        int startIdx = t * pathsPerThread;
        int endIdx = (t == threadsToUse - 1) ? numPaths : (t + 1) * pathsPerThread;

        threads.emplace_back(buildPathsWorker, startIdx, endIdx, S0, r,
            sigma, dt, steps, std::ref(paths));
    }

    for (auto& thread : threads) {
        thread.join();
    }
    threads.clear();

    for (int t = 0; t < threadsToUse; t++) {
        int startIdx = t * pathsPerThread;
        int endIdx = (t == threadsToUse - 1) ? numPaths : (t + 1) * pathsPerThread;

        threads.emplace_back(calculatePayoffWorker, startIdx, endIdx,
            std::ref(paths), std::ref(optionValues),
            K, steps, std::ref(optionType));
    }

    for (auto& thread : threads) {
        thread.join();
    }

    // Backward induction - Low estimator method with improved boundary
    for (int j = steps - 1; j >= 0; j--) {
        // Calculate exercise boundary at this time step
        double exerciseBoundary = calculateExerciseBoundary(paths, optionValues, j, K, optionType);

        for (int i = 0; i < numPaths; i++) {
            double exerciseValue = 0.0;
            if (optionType == "Call") {
                exerciseValue = std::max(0.0, paths[i][j] - K);
            }
            else if (optionType == "Put") {
                exerciseValue = std::max(0.0, K - paths[i][j]);
            }
            // Exercise decision based on boundary
            bool shouldExercise = false;
            if (optionType == "Call" && paths[i][j] > exerciseBoundary) {
                shouldExercise = true;
            }
            else if (optionType == "Put" && paths[i][j] < exerciseBoundary) {
                shouldExercise = true;
            }

            optionValues[i][j] = shouldExercise ? exerciseValue : optionValues[i][j + 1] * discount;
        }
    }

    // Final option price calculation
    double sum = 0.0;
    for (int i = 0; i < numPaths; i++) {
        sum += optionValues[i][0];
    }
    optionPrice = sum / numPaths;
}

double RandomLowTree::GetThePrice() {
    BuildTree(); // Ensure tree is built
    return optionPrice;
}
#include "Random.h"

// Static member definitions
std::mt19937 Random::generator;                     // Mersenne Twister PRNG engine
std::normal_distribution<double> Random::normal(0.0, 1.0);  // Standard normal distribution (mean=0, stddev=1)
bool Random::initialized = false;
#pragma once

#include "PayOff.h"
#include "PayOffFactory.h"
#include "TrinomialTree.h"
#include "RandomTree.h"

// Trinomial Tree American Call Option
class TTCall : public PayOff {
public:
 
    TTCall(double S0, double K, double r, double sigma, double T, int steps);
    virtual ~TTCall();

    // Calculate and return option price using trinomial tree
    double GetPrice() const override;

    // Return option type identifier
    std::string GetID() const override;

private:
    TrinomialTree tree;      // Trinomial tree pricing model
    double cachedPrice;     // Cached price for performance
};

// Trinomial Tree American Put Option
class TTPut : public PayOff {
public:
    TTPut(double S0, double K, double r, double sigma, double T, int steps);
    virtual ~TTPut();

    double GetPrice() const override;
    std::string GetID() const override;

private:
    TrinomialTree tree;     // Trinomial tree pricing model
    double cachedPrice;    // Cached price for performance
};

// Random Tree American Call Option (High Estimator)
class RTCallH : public PayOff {
public:
    RTCallH(double S0, double K, double r, double sigma, double T, int steps);
    virtual ~RTCallH();

    double GetPrice() const override;
    std::string GetID() const override;

private:
    RandomHighTree tree;    // Random tree with high bias estimator
    double cachedPrice;    // Cached price for performance
};

// Random Tree American Call Option (Low Estimator)
class RTCallL : public PayOff {
public:
    RTCallL(double S0, double K, double r, double sigma, double T, int steps);
    virtual ~RTCallL();

    double GetPrice() const override;
    std::string GetID() const override;

private:
    RandomLowTree tree;     // Random tree with low bias estimator
    double cachedPrice;    // Cached price for performance
};

// Random Tree American Put Option (High Estimator)
class RTPutH : public PayOff {
public:
    RTPutH(double S0, double K, double r, double sigma, double T, int steps);
    virtual ~RTPutH();

    double GetPrice() const override;
    std::string GetID() const override;

private:
    RandomHighTree tree;    // Random tree with high bias estimator
    double cachedPrice;    // Cached price for performance
};

// Random Tree American Put Option (Low Estimator)
class RTPutL : public PayOff {
public:
    RTPutL(double S0, double K, double r, double sigma, double T, int steps);
    virtual ~RTPutL();

    double GetPrice() const override;
    std::string GetID() const override;

private:
    RandomLowTree tree;     // Random tree with low bias estimator
    double cachedPrice;    // Cached price for performance
};

// Factory class for creating Trinomial Tree Call options
class TTCallConstructible : public PayOffConstructible {
public:
    // Create option from argument list
    std::unique_ptr<PayOff> Create(const ArgumentList& args) const override;

    // Clone the factory
    std::unique_ptr<PayOffConstructible> Clone() const override;
};

// Factory class for creating Trinomial Tree Put options
class TTPutConstructible : public PayOffConstructible {
public:
    std::unique_ptr<PayOff> Create(const ArgumentList& args) const override;
    std::unique_ptr<PayOffConstructible> Clone() const override;
};

// Factory class for creating Random Tree Call options (High Estimator)
class RTCallHConstructible : public PayOffConstructible {
public:
    std::unique_ptr<PayOff> Create(const ArgumentList& args) const override;
    std::unique_ptr<PayOffConstructible> Clone() const override;
};

// Factory class for creating Random Tree Call options (Low Estimator)
class RTCallLConstructible : public PayOffConstructible {
public:
    std::unique_ptr<PayOff> Create(const ArgumentList& args) const override;
    std::unique_ptr<PayOffConstructible> Clone() const override;
};

// Factory class for creating Random Tree Put options (High Estimator)
class RTPutHConstructible : public PayOffConstructible {
public:
    std::unique_ptr<PayOff> Create(const ArgumentList& args) const override;
    std::unique_ptr<PayOffConstructible> Clone() const override;
};

// Factory class for creating Random Tree Put options (Low Estimator)
class RTPutLConstructible : public PayOffConstructible {
public:
    std::unique_ptr<PayOff> Create(const ArgumentList& args) const override;
    std::unique_ptr<PayOffConstructible> Clone() const override;
};
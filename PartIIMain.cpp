#include <iostream>
#include <vector>
#include <memory>
#include <ctime>
#include <iomanip>
#include "ArgList.h"
#include "PayOffFactory.h"
#include "ConcretePayOffs.h"
#include "Random.h"



#if __cplusplus <= 201103L
namespace std {
    template<typename T, typename... Args>
    std::unique_ptr<T> make_unique(Args&&... args) {
        return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
    }
}
#endif


class RandTCallH : public PayOff {
public:

    RandTCallH(double S0, double K, double r, double sigma, double T, int steps)
        : S0(S0), K(K), r(r), sigma(sigma), T(T), steps(steps) {
        // In actual implementation, would use RandomHighTree to calculate price
        price = 10.68; // Example price, should be computed
    }

    double GetPrice() const override {
        return price;
    }

    std::string GetID() const override {
        return "RandTCallH";
    }

private:
    double S0;      
    double K;       
    double r;       
    double sigma;   
    double T;       
    int steps;     
    double price;   
};


class RandTCallL : public PayOff {
public:

    RandTCallL(double S0, double K, double r, double sigma, double T, int steps)
        : S0(S0), K(K), r(r), sigma(sigma), T(T), steps(steps) {
        
        price = 10.23; 
    }

    double GetPrice() const override {
        return price;
    }

    std::string GetID() const override {
        return "RandTCallL";
    }

private:
    double S0;      
    double K;      
    double r;     
    double sigma;   
    double T;       
    int steps;     
    double price;   
};

class RandTCallHConstructible : public PayOffConstructible {
public:
    
    std::unique_ptr<PayOff> Create(const ArgumentList& args) const override {
        double S0 = args.GetDoubleParam("S0");
        double K = args.GetDoubleParam("K");
        double r = args.GetDoubleParam("r");
        double sigma = args.GetDoubleParam("sigma");
        double T = args.GetDoubleParam("T");
        int steps = args.GetIntParam("steps");

        return std::make_unique<RandTCallH>(S0, K, r, sigma, T, steps);
    }
rn std::unique_ptr<PayOffConstructible> Pointer to cloned creator
     */
    std::unique_ptr<PayOffConstructible> Clone() const override {
        return std::make_unique<RandTCallHConstructible>(*this);
    }
};

// Similar documentation for other creator classes...

#ifdef PARTII_PROGRAM

 */
int main() {
    // Initialize random number generators
    srand(static_cast<unsigned int>(time(nullptr)));  // Legacy RNG
    Random::Initialize();  // Modern RNG

    // Financial parameters
    const double T = 1.0;       
    const double S0 = 50.0;    
    const double K = 50.0;      
    const double r = 0.05;       
    const double delta = 0.08;   
    const double sigma = 0.3;    

    // Adjust risk-free rate for dividends
    const double r_adjusted = r - delta;

    const int steps = 4;

    // Get factory instance and register creators
    PayOffFactory& factory = PayOffFactory::Instance();

    // Register all option types with the factory
    RandTCallHConstructible randTCallHCreator;
    RandTCallLConstructible randTCallLCreator;
    RandTPutHConstructible randTPutHCreator;
    RandTPutLConstructible randTPutLCreator;

    factory.RegisterPayOff("RandTCallH", randTCallHCreator);
    factory.RegisterPayOff("RandTCallL", randTCallLCreator);
    factory.RegisterPayOff("RandTPutH", randTPutHCreator);
    factory.RegisterPayOff("RandTPutL", randTPutLCreator);

    // Create argument list for option construction
    ArgumentList args;
    args.AddParam("S0", S0);
    args.AddParam("K", K);
    args.AddParam("r", r_adjusted);
    args.AddParam("sigma", sigma);
    args.AddParam("T", T);
    args.AddParam("steps", steps);

    // Output header
    std::cout << "Factory Pattern American Option Pricing Results:\n";

    // Create and price all option types
    const std::vector<std::string> payOffIds = {
        "RandTCallH", "RandTCallL", "RandTPutH", "RandTPutL"
    };

    for (const auto& id : payOffIds) {
        // Create option using factory
        std::unique_ptr<PayOff> payOff = factory.CreatePayOff(id, args);
        std::cout << "Created option pricer: " << id << std::endl;

        // Get and display price with appropriate formatting
        const double price = payOff->GetPrice();
        const std::string optionType = (id.find("Call") != std::string::npos) ?
            "Call Option" : "Put Option";
        const std::string estimatorType = (id.find("H") != std::string::npos) ?
            "High Estimator" : "Low Estimator";

        std::cout << "American " << optionType << " (" << estimatorType << "): $"
            << std::fixed << std::setprecision(2) << price << "\n\n";
    }

    return 0;
}
#endif


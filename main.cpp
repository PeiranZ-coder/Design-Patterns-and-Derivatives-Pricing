#include <iostream>
#include <vector>
#include <memory>
#include <ctime>
#include <iomanip>
#include "TrinomialTree.h"
#include "RandomTree.h"
#include "PayOffFactory.h"
#include "ConcretePayOffs.h"
#include "ObservableTrees.h"
#include "OptionPricingReportWriter.h"
#include "GreeksCalculator.h"
#include "ReportGenerator.h"
#include "SensitivityAnalyzer.h"


namespace boost {
    template<typename T>
    using shared_ptr = std::shared_ptr<T>;

    template<typename T, typename... Args>
    std::shared_ptr<T> make_shared(Args&&... args) {
        return std::make_shared<T>(std::forward<Args>(args)...);
    }
}


void Part1() {
    std::cout << "\n=== Part I: TrinomialTree American Option Pricing ===" << std::endl;

    // Fixed financial parameters
    const double T = 1.0;       
    const double S0 = 50.0;      
    const double K = 50.0;       
    const double r = 0.05;       
    const double delta = 0.08;   
    const double sigma = 0.3;    

    // Adjust risk-free rate for dividends (r - δ)
    const double r_adjusted = r - delta;

    const std::vector<double> exerciseTimes = { 0.0, T / 4, T / 2, 3 * T / 4, T };
    const int steps = 4; 

    TrinomialTree callTree(S0, K, r_adjusted, sigma, T, steps, "Call");
    const double callPrice = callTree.GetThePrice();

    TrinomialTree putTree(S0, K, r_adjusted, sigma, T, steps, "Put");
    const double putPrice = putTree.GetThePrice();

    std::cout << "BinomialTree Call Price: " << std::fixed << std::setprecision(2)
        << callPrice << std::endl;
    std::cout << "BinomialTree Put Price: " << std::fixed << std::setprecision(2)
        << putPrice << std::endl << std::endl;
}


void Part2() {
    std::cout << "\n=== Part II: RandomTree American Option Pricing ===" << std::endl;

    const double T = 1.0;
    const double S0 = 50.0;
    const double K = 50.0;
    const double r = 0.05;
    const double delta = 0.08;
    const double sigma = 0.3;
    const double r_adjusted = r - delta;

    // Exercise schedule
    const std::vector<double> exerciseTimes = { 0.0, T / 4, T / 2, 3 * T / 4, T };
    const int steps = 4;
    const int numRuns = 100; 

    double highCallSum = 0.0;
    double lowCallSum = 0.0;
    double highPutSum = 0.0;
    double lowPutSum = 0.0;


    for (int i = 0; i < numRuns; i++) {

        RandomHighTree highCallTree(S0, K, r_adjusted, sigma, T, steps, "Call");
        RandomLowTree lowCallTree(S0, K, r_adjusted, sigma, T, steps, "Call");

        highCallSum += highCallTree.GetThePrice();
        lowCallSum += lowCallTree.GetThePrice();


        RandomHighTree highPutTree(S0, K, r_adjusted, sigma, T, steps, "Put");
        RandomLowTree lowPutTree(S0, K, r_adjusted, sigma, T, steps, "Put");

        highPutSum += highPutTree.GetThePrice();
        lowPutSum += lowPutTree.GetThePrice();
    }


    const double highCallAvg = highCallSum / numRuns;
    const double lowCallAvg = lowCallSum / numRuns;
    const double highPutAvg = highPutSum / numRuns;
    const double lowPutAvg = lowPutSum / numRuns;

    std::cout << "RandomHighTree (n=" << numRuns << " averages):" << std::endl;
    std::cout << "- Call Price (High Estimator): " << std::fixed << std::setprecision(2)
        << highCallAvg << std::endl;
    std::cout << "- Put Price (High Estimator): " << std::fixed << std::setprecision(2)
        << highPutAvg << std::endl << std::endl;

    std::cout << "RandomLowTree (n=" << numRuns << " averages):" << std::endl;
    std::cout << "- Call Price (Low Estimator): " << std::fixed << std::setprecision(2)
        << lowCallAvg << std::endl;
    std::cout << "- Put Price (Low Estimator): " << std::fixed << std::setprecision(2)
        << lowPutAvg << std::endl << std::endl;
}


void Part3() {
    std::cout << "\n=== Part III: PayOffFactory Pattern for Option Pricing ===" << std::endl;

    const double T = 1.0;
    const double S0 = 50.0;
    const double K = 50.0;
    const double r = 0.05;
    const double delta = 0.08;
    const double sigma = 0.3;
    const double r_adjusted = r - delta;
    const std::vector<double> exerciseTimes = { 0.0, T / 4, T / 2, 3 * T / 4, T };
    const int steps = 4;


    PayOffFactory& factory = PayOffFactory::Instance();


    TTCallConstructible ttCallCreator;
    TTPutConstructible ttPutCreator;
    RTCallHConstructible rtCallHCreator;
    RTCallLConstructible rtCallLCreator;
    RTPutHConstructible rtPutHCreator;
    RTPutLConstructible rtPutLCreator;

    factory.RegisterPayOff("TTCall", ttCallCreator);
    factory.RegisterPayOff("TTPut", ttPutCreator);
    factory.RegisterPayOff("RTCallH", rtCallHCreator);
    factory.RegisterPayOff("RTCallL", rtCallLCreator);
    factory.RegisterPayOff("RTPutH", rtPutHCreator);
    factory.RegisterPayOff("RTPutL", rtPutLCreator);


    ArgumentList args;
    args.AddParam("S0", S0);
    args.AddParam("K", K);
    args.AddParam("r", r_adjusted);
    args.AddParam("sigma", sigma);
    args.AddParam("T", T);
    args.AddParam("steps", steps);


    const std::vector<std::string> payOffIds = { "TTCall", "TTPut", "RTCallH", "RTCallL", "RTPutH", "RTPutL" };

    for (const auto& id : payOffIds) {
        std::unique_ptr<PayOff> payOff = factory.CreatePayOff(id, args);
        const double price = payOff->GetPrice();
        std::cout << "Option ID: " << std::setw(8) << id
            << ", Price: " << std::fixed << std::setprecision(2) << price << std::endl;
    }
}


void Part4() {
    std::cout << "\n=== Part IV: Observer Pattern for Option Pricing Report ===" << std::endl;
    std::cout << "Creating and registering option pricers..." << std::endl;

    // Fixed financial parameters (same as previous parts)
    const double T = 1.0;
    const double S0 = 50.0;
    const double K = 50.0;
    const double r = 0.05;
    const double delta = 0.08;
    const double sigma = 0.3;
    const double r_adjusted = r - delta;
    const std::vector<double> exerciseTimes = { 0.0, T / 4, T / 2, 3 * T / 4, T };
    const int steps = 4;

 
    PayOffFactory& factory = PayOffFactory::Instance();
    factory.ClearCreators(); // Clear previous registrations


    ObservableRTCallHConstructible rtCallHCreator;
    ObservableRTCallLConstructible rtCallLCreator;
    ObservableRTPutHConstructible rtPutHCreator;
    ObservableRTPutLConstructible rtPutLCreator;

    factory.RegisterPayOff("RTCallH", rtCallHCreator);
    factory.RegisterPayOff("RTCallL", rtCallLCreator);
    factory.RegisterPayOff("RTPutH", rtPutHCreator);
    factory.RegisterPayOff("RTPutL", rtPutLCreator);


    ArgumentList args;
    args.AddParam("S0", S0);
    args.AddParam("K", K);
    args.AddParam("r", r_adjusted);
    args.AddParam("sigma", sigma);
    args.AddParam("T", T);
    args.AddParam("steps", steps);

    // Custom reporter with 6 decimal precision
    class CustomOptionPricingReportWriter : public Observer {
    public:
        void RegisterPricer(const std::string& pricerId, TreeObservable* pricer) {
            pricers[pricerId] = pricer;
            pricer->registerObserver(this);
        }

        void update(Observable* source) override {
            if (auto pricer = dynamic_cast<TreeObservable*>(source)) {
                std::cout << "Option ID: " << pricer->GetID()
                    << ", Price: " << std::fixed << std::setprecision(6)
                    << pricer->GetPrice() << std::endl;
            }
        }

    private:
        std::map<std::string, TreeObservable*> pricers;
    };


    auto reporter = std::make_shared<CustomOptionPricingReportWriter>();
    std::vector<std::unique_ptr<PayOff>> payOffs;
    const std::vector<std::string> payOffIds = { "RTCallH", "RTCallL", "RTPutH", "RTPutL" };

    for (const auto& id : payOffIds) {
        auto payOff = factory.CreatePayOff(id, args);
        if (auto tree = dynamic_cast<TreeObservable*>(payOff.get())) {
            reporter->RegisterPricer(id, tree);
            payOffs.push_back(std::move(payOff));
        }
    }


    std::cout << "\nCalculating option prices (observer notifications):" << std::endl;
    for (auto& payOff : payOffs) {
        if (auto tree = dynamic_cast<TreeObservable*>(payOff.get())) {
            tree->CalculatePrice();
        }
    }
}

// Parts 5 and 6 would be implemented similarly with appropriate documentation

#ifdef MAIN_PROGRAM

int main() {
    
    srand(static_cast<unsigned int>(time(nullptr)));
    Random::Initialize();

    try {

        Part1();
        Part2();
        Part3();
        Part4();

        std::cout << "\nAll tests completed successfully!" << std::endl;
        return 0;
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}
#endif
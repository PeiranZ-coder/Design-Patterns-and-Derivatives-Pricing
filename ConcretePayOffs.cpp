#include "ConcretePayOffs.h"
#include <stdexcept>

// TTCall (Trinomial Tree Call Option) Implementation
TTCall::TTCall(double S0, double K, double r, double sigma, double T, int steps)
    : tree(S0, K, r, sigma, T, steps, "Call") {  // Initialize trinomial tree for call option
    tree.BuildTree();                            // Construct the price tree
    cachedPrice = tree.GetOptionPrice();         // Cache the calculated option price
}

TTCall::~TTCall() {
    // Destructor - no explicit cleanup needed as members are self-managing
}

double TTCall::GetPrice() const {
    return cachedPrice;  // Return the pre-calculated option price
}

std::string TTCall::GetID() const {
    return "TTCall";     // Return identifier for trinomial tree call option
}

// TTPut (Trinomial Tree Put Option) Implementation
TTPut::TTPut(double S0, double K, double r, double sigma, double T, int steps)
    : tree(S0, K, r, sigma, T, steps, "Put") {  // Initialize trinomial tree for put option
    tree.BuildTree();                           // Construct the price tree
    cachedPrice = tree.GetOptionPrice();        // Cache the calculated option price
}

TTPut::~TTPut() {
}

double TTPut::GetPrice() const {
    return cachedPrice;  // Return the pre-calculated option price
}

std::string TTPut::GetID() const {
    return "TTPut";      // Return identifier for trinomial tree put option
}

// RTCallH (Random Tree Call Option - High Estimator) Implementation
RTCallH::RTCallH(double S0, double K, double r, double sigma, double T, int steps)
    : tree(S0, K, r, sigma, T, steps, "Call") {  // Initialize random tree with high estimator
    tree.BuildTree();                            // Construct the random price paths
    cachedPrice = tree.GetOptionPrice();         // Cache the calculated option price
}

RTCallH::~RTCallH() {
}

double RTCallH::GetPrice() const {
    return cachedPrice;  // Return the pre-calculated option price
}

std::string RTCallH::GetID() const {
    return "RTCallH";   
}

// RTCallL (Random Tree Call Option - Low Estimator) Implementation
RTCallL::RTCallL(double S0, double K, double r, double sigma, double T, int steps)
    : tree(S0, K, r, sigma, T, steps, "Call") {  
    tree.BuildTree();                           
    cachedPrice = tree.GetOptionPrice();         
}

RTCallL::~RTCallL() {
}

double RTCallL::GetPrice() const {
    return cachedPrice;  // Return the pre-calculated option price
}

std::string RTCallL::GetID() const {
    return "RTCallL";    // Return identifier for random tree call (low estimator)
}

// RTPutH (Random Tree Put Option - High Estimator) Implementation
RTPutH::RTPutH(double S0, double K, double r, double sigma, double T, int steps)
    : tree(S0, K, r, sigma, T, steps, "Put") { 
    tree.BuildTree();                           
    cachedPrice = tree.GetOptionPrice();        
}

RTPutH::~RTPutH() {
}

double RTPutH::GetPrice() const {
    return cachedPrice;  // Return the pre-calculated option price
}

std::string RTPutH::GetID() const {
    return "RTPutH";     
}

// RTPutL (Random Tree Put Option - Low Estimator) Implementation
RTPutL::RTPutL(double S0, double K, double r, double sigma, double T, int steps)
    : tree(S0, K, r, sigma, T, steps, "Put") {  
    tree.BuildTree();                          
    cachedPrice = tree.GetOptionPrice();      
}

RTPutL::~RTPutL() {
}

double RTPutL::GetPrice() const {
    return cachedPrice;  
}

std::string RTPutL::GetID() const {
    return "RTPutL";     
}

// Factory Implementation for TTCall (Trinomial Tree Call Option)
std::unique_ptr<PayOff> TTCallConstructible::Create(const ArgumentList& args) const {
    // Extract all required parameters from the argument list
    double S0 = args.GetDoubleParam("S0");       // Current stock price
    double K = args.GetDoubleParam("K");         
    double r = args.GetDoubleParam("r");         
    double sigma = args.GetDoubleParam("sigma");   
    double T = args.GetDoubleParam("T");        
    int steps = args.GetIntParam("steps");        

    return std::make_unique<TTCall>(S0, K, r, sigma, T, steps);
}

std::unique_ptr<PayOffConstructible> TTCallConstructible::Clone() const {
    return std::make_unique<TTCallConstructible>(*this);  // Create a copy of this factory
}

// Factory Implementation for TTPut (Trinomial Tree Put Option)
std::unique_ptr<PayOff> TTPutConstructible::Create(const ArgumentList& args) const {
    double S0 = args.GetDoubleParam("S0");
    double K = args.GetDoubleParam("K");
    double r = args.GetDoubleParam("r");
    double sigma = args.GetDoubleParam("sigma");
    double T = args.GetDoubleParam("T");
    int steps = args.GetIntParam("steps");

    return std::make_unique<TTPut>(S0, K, r, sigma, T, steps);
}

std::unique_ptr<PayOffConstructible> TTPutConstructible::Clone() const {
    return std::make_unique<TTPutConstructible>(*this);
}

// Factory Implementation for RTCallH (Random Tree Call - High Estimator)
std::unique_ptr<PayOff> RTCallHConstructible::Create(const ArgumentList& args) const {
    double S0 = args.GetDoubleParam("S0");
    double K = args.GetDoubleParam("K");
    double r = args.GetDoubleParam("r");
    double sigma = args.GetDoubleParam("sigma");
    double T = args.GetDoubleParam("T");
    int steps = args.GetIntParam("steps");

    return std::make_unique<RTCallH>(S0, K, r, sigma, T, steps);
}

std::unique_ptr<PayOffConstructible> RTCallHConstructible::Clone() const {
    return std::make_unique<RTCallHConstructible>(*this);
}

// Factory Implementation for RTCallL (Random Tree Call - Low Estimator)
std::unique_ptr<PayOff> RTCallLConstructible::Create(const ArgumentList& args) const {
    double S0 = args.GetDoubleParam("S0");
    double K = args.GetDoubleParam("K");
    double r = args.GetDoubleParam("r");
    double sigma = args.GetDoubleParam("sigma");
    double T = args.GetDoubleParam("T");
    int steps = args.GetIntParam("steps");

    return std::make_unique<RTCallL>(S0, K, r, sigma, T, steps);
}

std::unique_ptr<PayOffConstructible> RTCallLConstructible::Clone() const {
    return std::make_unique<RTCallLConstructible>(*this);
}

// Factory Implementation for RTPutH (Random Tree Put - High Estimator)
std::unique_ptr<PayOff> RTPutHConstructible::Create(const ArgumentList& args) const {
    double S0 = args.GetDoubleParam("S0");
    double K = args.GetDoubleParam("K");
    double r = args.GetDoubleParam("r");
    double sigma = args.GetDoubleParam("sigma");
    double T = args.GetDoubleParam("T");
    int steps = args.GetIntParam("steps");

    return std::make_unique<RTPutH>(S0, K, r, sigma, T, steps);
}

std::unique_ptr<PayOffConstructible> RTPutHConstructible::Clone() const {
    return std::make_unique<RTPutHConstructible>(*this);
}

// Factory Implementation for RTPutL (Random Tree Put - Low Estimator)
std::unique_ptr<PayOff> RTPutLConstructible::Create(const ArgumentList& args) const {
    double S0 = args.GetDoubleParam("S0");
    double K = args.GetDoubleParam("K");
    double r = args.GetDoubleParam("r");
    double sigma = args.GetDoubleParam("sigma");
    double T = args.GetDoubleParam("T");
    int steps = args.GetIntParam("steps");

    return std::make_unique<RTPutL>(S0, K, r, sigma, T, steps);
}

std::unique_ptr<PayOffConstructible> RTPutLConstructible::Clone() const {
    return std::make_unique<RTPutLConstructible>(*this);
}
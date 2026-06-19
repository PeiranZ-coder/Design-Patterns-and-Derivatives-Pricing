#include "ObservableTrees.h"

// ObservableTrinomialTree 
ObservableTrinomialTree::ObservableTrinomialTree(double S0, double K, double r, double sigma, double T, int steps, std::string optionType, std::string id)
    : tree(S0, K, r, sigma, T, steps, optionType), id(id) {

    tree.BuildTree();  
    optionPrice = tree.GetOptionPrice();
}

ObservableTrinomialTree::~ObservableTrinomialTree() {
}

double ObservableTrinomialTree::GetPrice() const {

    return optionPrice;  
}

std::string ObservableTrinomialTree::GetID() const {
    return id;
}

// ObservableRandomHighTree
ObservableRandomHighTree::ObservableRandomHighTree(double S0, double K, double r, double sigma, double T, int steps, std::string optionType, std::string id)
    : tree(S0, K, r, sigma, T, steps, optionType), id(id) {

    tree.BuildTree(); 
    optionPrice = tree.GetOptionPrice();
}

ObservableRandomHighTree::~ObservableRandomHighTree() {
}

double ObservableRandomHighTree::GetPrice() const {

    return optionPrice;  
}

std::string ObservableRandomHighTree::GetID() const {
    return id;
}

// ObservableRandomLowTree 
ObservableRandomLowTree::ObservableRandomLowTree(double S0, double K, double r, double sigma, double T, int steps, std::string optionType, std::string id)
    : tree(S0, K, r, sigma, T, steps, optionType), id(id) {
 
    tree.BuildTree(); 
    optionPrice = tree.GetOptionPrice();
}

ObservableRandomLowTree::~ObservableRandomLowTree() {
}

double ObservableRandomLowTree::GetPrice() const {
    
    return optionPrice; 
}

std::string ObservableRandomLowTree::GetID() const {
    return id;
}

// ObservableTTCallConstructible 
std::unique_ptr<PayOff> ObservableTTCallConstructible::Create(const ArgumentList& args) const {
    double S0 = args.GetDoubleParam("S0");
    double K = args.GetDoubleParam("K");
    double r = args.GetDoubleParam("r");
    double sigma = args.GetDoubleParam("sigma");
    double T = args.GetDoubleParam("T");
    int steps = args.GetIntParam("steps");
    
    return std::make_unique<ObservableTrinomialTree>(S0, K, r, sigma, T, steps, "Call", "TTCall");
}

std::unique_ptr<PayOffConstructible> ObservableTTCallConstructible::Clone() const {
    return std::make_unique<ObservableTTCallConstructible>(*this);
}

// ObservableTTPutConstructible 
std::unique_ptr<PayOff> ObservableTTPutConstructible::Create(const ArgumentList& args) const {
    double S0 = args.GetDoubleParam("S0");
    double K = args.GetDoubleParam("K");
    double r = args.GetDoubleParam("r");
    double sigma = args.GetDoubleParam("sigma");
    double T = args.GetDoubleParam("T");
    int steps = args.GetIntParam("steps");
    
    return std::make_unique<ObservableTrinomialTree>(S0, K, r, sigma, T, steps, "Put", "TTPut");
}

std::unique_ptr<PayOffConstructible> ObservableTTPutConstructible::Clone() const {
    return std::make_unique<ObservableTTPutConstructible>(*this);
}

// ObservableRTCallHConstructible
std::unique_ptr<PayOff> ObservableRTCallHConstructible::Create(const ArgumentList& args) const {
    double S0 = args.GetDoubleParam("S0");
    double K = args.GetDoubleParam("K");
    double r = args.GetDoubleParam("r");
    double sigma = args.GetDoubleParam("sigma");
    double T = args.GetDoubleParam("T");
    int steps = args.GetIntParam("steps");
    
    return std::make_unique<ObservableRandomHighTree>(S0, K, r, sigma, T, steps, "Call", "RTCallH");
}

std::unique_ptr<PayOffConstructible> ObservableRTCallHConstructible::Clone() const {
    return std::make_unique<ObservableRTCallHConstructible>(*this);
}

// ObservableRTCallLConstructible 
std::unique_ptr<PayOff> ObservableRTCallLConstructible::Create(const ArgumentList& args) const {
    double S0 = args.GetDoubleParam("S0");
    double K = args.GetDoubleParam("K");
    double r = args.GetDoubleParam("r");
    double sigma = args.GetDoubleParam("sigma");
    double T = args.GetDoubleParam("T");
    int steps = args.GetIntParam("steps");
    
    return std::make_unique<ObservableRandomLowTree>(S0, K, r, sigma, T, steps, "Call", "RTCallL");
}

std::unique_ptr<PayOffConstructible> ObservableRTCallLConstructible::Clone() const {
    return std::make_unique<ObservableRTCallLConstructible>(*this);
}

// ObservableRTPutHConstructible 
std::unique_ptr<PayOff> ObservableRTPutHConstructible::Create(const ArgumentList& args) const {
    double S0 = args.GetDoubleParam("S0");
    double K = args.GetDoubleParam("K");
    double r = args.GetDoubleParam("r");
    double sigma = args.GetDoubleParam("sigma");
    double T = args.GetDoubleParam("T");
    int steps = args.GetIntParam("steps");
    
    return std::make_unique<ObservableRandomHighTree>(S0, K, r, sigma, T, steps, "Put", "RTPutH");
}

std::unique_ptr<PayOffConstructible> ObservableRTPutHConstructible::Clone() const {
    return std::make_unique<ObservableRTPutHConstructible>(*this);
}

// ObservableRTPutLConstructible 
std::unique_ptr<PayOff> ObservableRTPutLConstructible::Create(const ArgumentList& args) const {
    double S0 = args.GetDoubleParam("S0");
    double K = args.GetDoubleParam("K");
    double r = args.GetDoubleParam("r");
    double sigma = args.GetDoubleParam("sigma");
    double T = args.GetDoubleParam("T");
    int steps = args.GetIntParam("steps");
    
    return std::make_unique<ObservableRandomLowTree>(S0, K, r, sigma, T, steps, "Put", "RTPutL");
}

std::unique_ptr<PayOffConstructible> ObservableRTPutLConstructible::Clone() const {
    return std::make_unique<ObservableRTPutLConstructible>(*this);
} 
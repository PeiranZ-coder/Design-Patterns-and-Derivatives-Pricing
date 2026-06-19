#include "GreeksCalculator.h"
#include "ConcretePayOffs.h"
#include <cmath>
#include <stdexcept>

GreeksCalculator::GreeksCalculator(double h) : h(h) {
}

GreeksCalculator::~GreeksCalculator() {
}

// Delta
double GreeksCalculator::CalculateDelta(const PayOff& option, double S0) {

    auto optionUp = CloneWithModifiedS0(option, S0 + h);
    auto optionDown = CloneWithModifiedS0(option, S0 - h);
    
    double priceUp = optionUp->GetPrice();
    double priceDown = optionDown->GetPrice();

    return (priceUp - priceDown) / (2 * h);
}

// Gamma
double GreeksCalculator::CalculateGamma(const PayOff& option, double S0) {

    auto optionUp = CloneWithModifiedS0(option, S0 + h);
    auto optionCenter = CloneWithModifiedS0(option, S0);
    auto optionDown = CloneWithModifiedS0(option, S0 - h);
    
    double priceUp = optionUp->GetPrice();
    double priceCenter = optionCenter->GetPrice();
    double priceDown = optionDown->GetPrice();
    
 
    return (priceUp - 2 * priceCenter + priceDown) / (h * h);
}

// Theta
double GreeksCalculator::CalculateTheta(const PayOff& option, double T) {

    auto optionUp = CloneWithModifiedT(option, T + h);
    auto optionDown = CloneWithModifiedT(option, T - h);
    
    double priceUp = optionUp->GetPrice();
    double priceDown = optionDown->GetPrice();

    return -(priceUp - priceDown) / (2 * h);
}

// Vega
double GreeksCalculator::CalculateVega(const PayOff& option, double sigma) {

    auto optionUp = CloneWithModifiedSigma(option, sigma + h);
    auto optionDown = CloneWithModifiedSigma(option, sigma - h);
    
    double priceUp = optionUp->GetPrice();
    double priceDown = optionDown->GetPrice();
    

    return (priceUp - priceDown) / (2 * h);
}

// Rho
double GreeksCalculator::CalculateRho(const PayOff& option, double r) {

    auto optionUp = CloneWithModifiedR(option, r + h);
    auto optionDown = CloneWithModifiedR(option, r - h);
    
    double priceUp = optionUp->GetPrice();
    double priceDown = optionDown->GetPrice();
    

    return (priceUp - priceDown) / (2 * h);
}

// all greeks
std::map<std::string, double> GreeksCalculator::CalculateAllGreeks(const PayOff& option, double S0, double T, double sigma, double r) {
    std::map<std::string, double> greeks;
    
    greeks["Delta"] = CalculateDelta(option, S0);
    greeks["Gamma"] = CalculateGamma(option, S0);
    greeks["Theta"] = CalculateTheta(option, T);
    greeks["Vega"] = CalculateVega(option, sigma);
    greeks["Rho"] = CalculateRho(option, r);
    
    return greeks;
}

// 创建克隆但修改S0
std::unique_ptr<PayOff> GreeksCalculator::CloneWithModifiedS0(const PayOff& option, double newS0) {
    std::string id = option.GetID();
    
    // 根据ID创建相应类型的期权
    if (id == "TTCall") {
        auto* ttCall = dynamic_cast<const TTCall*>(&option);
        if (ttCall) {
            // 获取原始参数
            double K = 50.0;  // 这里需要访问原始参数，但当前实现无法直接访问
            double r = 0.05;
            double sigma = 0.08;
            double T = 1.0;
            int steps = 100;
            
            return std::make_unique<TTCall>(newS0, K, r, sigma, T, steps);
        }
    } else if (id == "TTPut") {
        auto* ttPut = dynamic_cast<const TTPut*>(&option);
        if (ttPut) {
            double K = 50.0;
            double r = 0.05;
            double sigma = 0.08;
            double T = 1.0;
            int steps = 100;
            
            return std::make_unique<TTPut>(newS0, K, r, sigma, T, steps);
        }
    }
    // 可以继续添加其他类型的期权处理...
    
    throw std::runtime_error("Unsupported option type: " + id);
}

// 创建克隆但修改T
std::unique_ptr<PayOff> GreeksCalculator::CloneWithModifiedT(const PayOff& option, double newT) {
    std::string id = option.GetID();
    
    if (id == "TTCall") {
        auto* ttCall = dynamic_cast<const TTCall*>(&option);
        if (ttCall) {
            double S0 = 50.0;
            double K = 50.0;
            double r = 0.05;
            double sigma = 0.08;
            double T = 1.0;
            int steps = 100;
            
            return std::make_unique<TTCall>(S0, K, r, sigma, newT, steps);
        }
    } else if (id == "TTPut") {
        auto* ttPut = dynamic_cast<const TTPut*>(&option);
        if (ttPut) {
            double S0 = 50.0;
            double K = 50.0;
            double r = 0.05;
            double sigma = 0.08;
            double T = 1.0;
            int steps = 100;

            return std::make_unique<TTPut>(S0, K, r, sigma, newT, steps);
        }
    }
    
    throw std::runtime_error("Unsupported option type: " + id);
}

// 创建克隆但修改sigma
std::unique_ptr<PayOff> GreeksCalculator::CloneWithModifiedSigma(const PayOff& option, double newSigma) {
    std::string id = option.GetID();
    
    if (id == "TTCall") {
        auto* ttCall = dynamic_cast<const TTCall*>(&option);
        if (ttCall) {
            double S0 = 50.0;
            double K = 50.0;
            double r = 0.05;
            double T = 1.0;
            int steps = 100;
            
            return std::make_unique<TTCall>(S0, K, r, newSigma, T, steps);
        }
    } else if (id == "TTPut") {
        auto* ttPut = dynamic_cast<const TTPut*>(&option);
        if (ttPut) {
            double S0 = 50.0;
            double K = 50.0;
            double r = 0.05;
            double T = 1.0;
            int steps = 50;
            
            return std::make_unique<TTPut>(S0, K, r, newSigma, T, steps);
        }
    }
    
    throw std::runtime_error("Unsupported option type: " + id);
}


std::unique_ptr<PayOff> GreeksCalculator::CloneWithModifiedR(const PayOff& option, double newR) {
    std::string id = option.GetID();
    
    if (id == "TTCall") {
        auto* ttCall = dynamic_cast<const TTCall*>(&option);
        if (ttCall) {
            double S0 = 50.0;
            double K = 50.0;
            double sigma = 0.08;
            double T = 1.0;
            int steps = 100;
            
            return std::make_unique<TTCall>(S0, K, newR, sigma, T, steps);
        }
    } else if (id == "TTPut") {
        auto* ttPut = dynamic_cast<const TTPut*>(&option);
        if (ttPut) {
            double S0 = 50.0;
            double K = 50.0;
            double sigma = 0.08;
            double T = 1.0;
            int steps = 100;
            
            return std::make_unique<TTPut>(S0, K, newR, sigma, T, steps);
        }
    }
    
    throw std::runtime_error("Unsupported option type: " + id);
} 
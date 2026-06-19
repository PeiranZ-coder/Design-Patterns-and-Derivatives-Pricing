// SensitivityAnalyzer.cpp 
#include "SensitivityAnalyzer.h"
#include "ConcretePayOffs.h"
#include <iostream>
#include <algorithm>
#include <iomanip>

// Default constructor
SensitivityAnalyzer::SensitivityAnalyzer() {
}

// Destructor
SensitivityAnalyzer::~SensitivityAnalyzer() {
}

// Analyzes how option price and Greeks change with underlying asset price
void SensitivityAnalyzer::AnalyzeAssetPriceImpact(const PayOff& option, double S0, double range, int steps) {
    AnalysisResult result;
    result.paramName = "AssetPrice";
    result.optionId = option.GetID();
    double step = 2 * range / steps;

    for (int i = 0; i <= steps; i++) {
        double newS0 = S0 - range + i * step;
        result.paramValues.push_back(newS0);

        // Create option copy with modified underlying price
        std::unique_ptr<PayOff> modifiedOption = greeksCalculator.CloneWithModifiedS0(option, newS0);
        if (modifiedOption) {
            // Record option price
            double price = modifiedOption->GetPrice();
            result.prices.push_back(price);

            // Calculate all Greeks (delta, gamma, etc.)
            auto greeks = greeksCalculator.CalculateAllGreeks(*modifiedOption, newS0, 1.0, 0.2, 0.05);

            for (const auto& greek : greeks) {
                result.greeksValues[greek.first].push_back(greek.second);
            }
        }
    }

    // Store completed analysis
    results.push_back(result);
}

// Analyzes how option price and Greeks change with volatility
void SensitivityAnalyzer::AnalyzeVolatilityImpact(const PayOff& option, double sigma, double range, int steps) {
    AnalysisResult result;
    result.paramName = "Volatility";
    result.optionId = option.GetID();

    double step = 2 * range / steps;

    for (int i = 0; i <= steps; i++) {
        // Ensure volatility stays positive
        double newSigma = std::max(0.01, sigma - range + i * step);
        result.paramValues.push_back(newSigma);

        // Create option copy with modified volatility
        std::unique_ptr<PayOff> modifiedOption = greeksCalculator.CloneWithModifiedSigma(option, newSigma);
        if (modifiedOption) {
            double price = modifiedOption->GetPrice();
            result.prices.push_back(price);

            auto greeks = greeksCalculator.CalculateAllGreeks(*modifiedOption, 100.0, 1.0, newSigma, 0.05);

            for (const auto& greek : greeks) {
                result.greeksValues[greek.first].push_back(greek.second);
            }
        }
    }

    results.push_back(result);
}

// Analyzes how option price and Greeks change with interest rate
void SensitivityAnalyzer::AnalyzeInterestRateImpact(const PayOff& option, double r, double range, int steps) {
    AnalysisResult result;
    result.paramName = "InterestRate";
    result.optionId = option.GetID();

    double step = 2 * range / steps;

    for (int i = 0; i <= steps; i++) {
        double newR = r - range + i * step;
        result.paramValues.push_back(newR);

        // Create option copy with modified interest rate
        std::unique_ptr<PayOff> modifiedOption = greeksCalculator.CloneWithModifiedR(option, newR);
        if (modifiedOption) {
            double price = modifiedOption->GetPrice();
            result.prices.push_back(price);

            auto greeks = greeksCalculator.CalculateAllGreeks(*modifiedOption, 100.0, 1.0, 0.2, newR);

            for (const auto& greek : greeks) {
                result.greeksValues[greek.first].push_back(greek.second);
            }
        }
    }

    results.push_back(result);
}

// Analyzes how option price and Greeks change with time to maturity
void SensitivityAnalyzer::AnalyzeMaturityImpact(const PayOff& option, double T, double range, int steps) {
    AnalysisResult result;
    result.paramName = "Maturity";
    result.optionId = option.GetID();

    double step = 2 * range / steps;

    for (int i = 0; i <= steps; i++) {
        // Ensure time to maturity stays positive
        double newT = std::max(0.01, T - range + i * step);
        result.paramValues.push_back(newT);

        // Create option copy with modified maturity
        std::unique_ptr<PayOff> modifiedOption = greeksCalculator.CloneWithModifiedT(option, newT);
        if (modifiedOption) {
            double price = modifiedOption->GetPrice();
            result.prices.push_back(price);

            auto greeks = greeksCalculator.CalculateAllGreeks(*modifiedOption, 100.0, newT, 0.2, 0.05);

            for (const auto& greek : greeks) {
                result.greeksValues[greek.first].push_back(greek.second);
            }
        }
    }

    results.push_back(result);
}

// Sets the report generator implementation
void SensitivityAnalyzer::SetReportGenerator(std::shared_ptr<ReportGenerator> reporter) {
    this->reporter = reporter;
}

// Generates formatted sensitivity analysis report
void SensitivityAnalyzer::GenerateReport() const {
    if (!reporter) {
        std::cerr << "Error: Report generator not set." << std::endl;
        return;
    }

    // Output analysis results to console
    for (const auto& result : results) {
        std::cout << "\n=== Sensitivity Analysis for " << result.optionId
            << " - " << result.paramName << " ===" << std::endl;

        // Print parameter values and corresponding prices
        std::cout << "\nParameter Values and Prices:" << std::endl;
        std::cout << std::string(40, '-') << std::endl;
        std::cout << std::setw(15) << result.paramName << std::setw(15) << "Price" << std::endl;
        for (size_t i = 0; i < result.paramValues.size(); i++) {
            std::cout << std::setw(15) << std::fixed << std::setprecision(4) << result.paramValues[i]
                << std::setw(15) << std::fixed << std::setprecision(6) << result.prices[i] << std::endl;
        }

        // Print Greek values for each parameter variation
        for (const auto& greek : result.greeksValues) {
            std::cout << "\nImpact on " << greek.first << ":" << std::endl;
            std::cout << std::string(40, '-') << std::endl;
            std::cout << std::setw(15) << result.paramName << std::setw(15) << greek.first << std::endl;
            for (size_t i = 0; i < result.paramValues.size(); i++) {
                std::cout << std::setw(15) << std::fixed << std::setprecision(4) << result.paramValues[i]
                    << std::setw(15) << std::fixed << std::setprecision(6) << greek.second[i] << std::endl;
            }
        }
    }

    // Generate formal report using configured reporter
    reporter->GenerateReport();
}
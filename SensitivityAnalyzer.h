#pragma once
// SensitivityAnalyzer.h - Header for sensitivity analysis of financial options
// Performs "what-if" analysis on option pricing parameters

#include <map>
#include <string>
#include <vector>
#include <memory>
#include "PayOff.h"
#include "GreeksCalculator.h"
#include "ReportGenerator.h"

// SensitivityAnalyzer class - Performs parameter sensitivity analysis for financial options
class SensitivityAnalyzer {
public:
    SensitivityAnalyzer();
    ~SensitivityAnalyzer();
    // steps: Number of analysis points in each direction
    void AnalyzeAssetPriceImpact(const PayOff& option, double S0, double range, int steps);


    void AnalyzeVolatilityImpact(const PayOff& option, double sigma, double range, int steps);// T: Base time to maturity value

    // r: Base interest rate value
    void AnalyzeInterestRateImpact(const PayOff& option, double r, double range, int steps);


    // T: Base time to maturity value
    void AnalyzeMaturityImpact(const PayOff& option, double T, double range, int steps);

    // reporter: Shared pointer to report generator instance
    void SetReportGenerator(std::shared_ptr<ReportGenerator> reporter);

    // Generates analysis report using configured report generator
    void GenerateReport() const;

private:
    // Structure to store analysis results for one parameter
    struct AnalysisResult {
        std::string paramName;       // Name of analyzed parameter 
        std::string optionId;       // Identifier of the analyzed option
        std::vector<double> paramValues;  // Range of parameter values tested
        std::vector<double> prices;       // Corresponding option prices
        std::map<std::string, std::vector<double>> greeksValues;  
    };

    std::vector<AnalysisResult> results;  
    std::shared_ptr<ReportGenerator> reporter;  
    GreeksCalculator greeksCalculator;    
};
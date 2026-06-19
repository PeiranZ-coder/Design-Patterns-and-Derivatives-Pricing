#pragma once
// ReportGenerator.h 

#include <string>
#include <vector>
#include <map>
#include <memory>
#include <fstream>
#include "PayOff.h"

// ReportGenerator abstract base class
// Defines interface for generating option pricing reports
class ReportGenerator {
public:
    ReportGenerator();
    virtual ~ReportGenerator();

    // Adds an option to the report
    virtual void AddOption(const std::string& id, const PayOff& option) = 0;

    // Adds sensitivity analysis results for an option
    virtual void AddSensitivityAnalysis(const std::string& optionId,
        const std::map<std::string, double>& greeks) = 0;

    // Generates the complete report
    virtual void GenerateReport() = 0;

    // Clears all stored data
    virtual void Clear() = 0;
};

// ConsoleReportGenerator class - Outputs reports to console
class ConsoleReportGenerator : public ReportGenerator {
public:
    ConsoleReportGenerator();
    ~ConsoleReportGenerator();

    // Implementation of ReportGenerator interface
    void AddOption(const std::string& id, const PayOff& option) override;
    void AddSensitivityAnalysis(const std::string& optionId,
        const std::map<std::string, double>& greeks) override;
    void GenerateReport() override;
    void Clear() override;

private:
    // Internal data structure for storing option information
    struct OptionData {
        std::string id;                     // Option identifier
        double price;                       // Calculated option price
        std::map<std::string, double> greeks;  // Greek values (delta, gamma, etc.)
    };

    std::vector<OptionData> options;  // Collection of options to report on
};

// CSVReportGenerator class - Outputs reports to CSV files
class CSVReportGenerator : public ReportGenerator {
public:
    // Constructor with output filename
    // filename: Path to output CSV file
    explicit CSVReportGenerator(const std::string& filename);
    ~CSVReportGenerator();

    // Implementation of ReportGenerator interface
    void AddOption(const std::string& id, const PayOff& option) override;
    void AddSensitivityAnalysis(const std::string& optionId,
        const std::map<std::string, double>& greeks) override;
    void GenerateReport() override;
    void Clear() override;

private:
    // Internal data structure for storing option information
    struct OptionData {
        std::string id;                     // Option identifier
        double price;                       // Calculated option price
        std::map<std::string, double> greeks;  // Greek values (delta, gamma, etc.)
    };

    std::vector<OptionData> options;  // Collection of options to report on
    std::string filename;             // Output file path
};
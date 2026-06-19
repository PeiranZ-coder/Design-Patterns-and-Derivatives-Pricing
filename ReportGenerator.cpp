#include "ReportGenerator.h"
#include <iostream>
#include <iomanip>
#include <fstream>

// Base class implementation
ReportGenerator::ReportGenerator() {
    // Base constructor - intentionally empty
}

ReportGenerator::~ReportGenerator() {
    // Base destructor - intentionally empty
}

// ConsoleReportGenerator implementation
ConsoleReportGenerator::ConsoleReportGenerator() {
    // Constructor - no initialization needed
}

ConsoleReportGenerator::~ConsoleReportGenerator() {
    // Destructor - no cleanup needed (vector handles its own memory)
}

void ConsoleReportGenerator::AddOption(const std::string& id, const PayOff& option) {
    // Create new option data entry
    OptionData data;
    data.id = id;
    data.price = option.GetPrice();  // Store current option price
    options.push_back(data);
}

void ConsoleReportGenerator::AddSensitivityAnalysis(const std::string& optionId,
    const std::map<std::string, double>& greeks) {
    // Find matching option in storage
    for (auto& option : options) {
        if (option.id == optionId) {
            option.greeks = greeks;  // Update Greek values
            return;
        }
    }

    // If option not found, create new entry with just Greeks
    OptionData data;
    data.id = optionId;
    data.price = 0.0;  // Unknown price
    data.greeks = greeks;
    options.push_back(data);
}

void ConsoleReportGenerator::GenerateReport() {
    // Print report header
    std::cout << "\n=== Option Pricing Report ===\n" << std::endl;

    // Print column headers with fixed width formatting
    std::cout << std::setw(10) << "Option ID"
        << std::setw(15) << "Price"
        << std::setw(15) << "Delta"
        << std::setw(15) << "Gamma"
        << std::setw(15) << "Theta"
        << std::setw(15) << "Vega"
        << std::setw(15) << "Rho" << std::endl;

    // Print separator line
    std::cout << std::string(100, '-') << std::endl;

    // Print each option's data
    for (const auto& option : options) {
        std::cout << std::setw(10) << option.id
            << std::setw(15) << std::fixed << std::setprecision(6) << option.price;

        // Print each Greek value (or 0.0 if not found)
        auto printGreek = [&](const std::string& name) {
            auto it = option.greeks.find(name);
            std::cout << std::setw(15) << std::fixed << std::setprecision(6)
                << (it != option.greeks.end() ? it->second : 0.0);
            };

        printGreek("Delta");
        printGreek("Gamma");
        printGreek("Theta");
        printGreek("Vega");
        printGreek("Rho");

        std::cout << std::endl;
    }

    std::cout << std::endl;
}

void ConsoleReportGenerator::Clear() {
    options.clear();  // Remove all stored options
}

// CSVReportGenerator implementation
CSVReportGenerator::CSVReportGenerator(const std::string& filename)
    : filename(filename) {  // Initialize with output filename
}

CSVReportGenerator::~CSVReportGenerator() {
    // Destructor - no cleanup needed (vector handles its own memory)
}

void CSVReportGenerator::AddOption(const std::string& id, const PayOff& option) {
    // Create new option data entry
    OptionData data;
    data.id = id;
    data.price = option.GetPrice();  // Store current option price
    options.push_back(data);
}

void CSVReportGenerator::AddSensitivityAnalysis(const std::string& optionId,
    const std::map<std::string, double>& greeks) {
    // Find matching option in storage
    for (auto& option : options) {
        if (option.id == optionId) {
            option.greeks = greeks;  // Update Greek values
            return;
        }
    }

    // If option not found, create new entry with just Greeks
    OptionData data;
    data.id = optionId;
    data.price = 0.0;  // Unknown price
    data.greeks = greeks;
    options.push_back(data);
}

void CSVReportGenerator::GenerateReport() {
    // Open output file
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Unable to open file " << filename << " for writing." << std::endl;
        return;
    }

    // Write CSV header
    file << "Option ID,Price,Delta,Gamma,Theta,Vega,Rho\n";

    // Write each option's data
    for (const auto& option : options) {
        file << option.id << "," << option.price;

        // Write each Greek value (or 0.0 if not found)
        auto writeGreek = [&](const std::string& name) {
            auto it = option.greeks.find(name);
            file << "," << (it != option.greeks.end() ? it->second : 0.0);
            };

        writeGreek("Delta");
        writeGreek("Gamma");
        writeGreek("Theta");
        writeGreek("Vega");
        writeGreek("Rho");

        file << "\n";
    }

    file.close();

    std::cout << "Report generated: " << filename << std::endl;
}

void CSVReportGenerator::Clear() {
    options.clear();  // Remove all stored options
}
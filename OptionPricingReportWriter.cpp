#include "OptionPricingReportWriter.h"
#include <iostream>


OptionPricingReportWriter::OptionPricingReportWriter()
    : currentPricer(nullptr) {  // Initialize 
}


OptionPricingReportWriter::~OptionPricingReportWriter() {
 
    for (auto& pair : pricers) {
        pair.second->unregisterObserver(this);
    }
    pricers.clear();  // Clear all entries from the map
}


void OptionPricingReportWriter::RegisterPricer(const std::string& pricerId,
    TreeObservable* pricer) {
    pricers[pricerId] = pricer;
    // Register this writer to receive updates from the pricer
    pricer->registerObserver(this);
}


void OptionPricingReportWriter::update(Observable* source) {
    TreeObservable* pricer = dynamic_cast<TreeObservable*>(source);

    if (pricer) {
        currentPricer = pricer;
        // Generate a price update report
        std::cout << "Option ID: " << pricer->GetID()
            << ", Price: " << pricer->GetPrice() << std::endl;
    }
}


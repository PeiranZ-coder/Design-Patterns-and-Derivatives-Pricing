#pragma once


#include "Observer.h"
#include "TreeObservable.h"
#include <map>
#include <string>
#include <memory>


class OptionPricingReportWriter : public Observer {
public:
    
    OptionPricingReportWriter();


    ~OptionPricingReportWriter();

 
    void RegisterPricer(const std::string& pricerId, TreeObservable* pricer);


    void update(Observable* source) override;

    TreeObservable* GetCurrentPricer() const { return currentPricer; }

private:
    std::map<std::string, TreeObservable*> pricers; ///< Map of registered pricers by ID
    TreeObservable* currentPricer; ///< Currently active pricer (last updated)

    // Prohibit copying
    OptionPricingReportWriter(const OptionPricingReportWriter&) = delete;
    OptionPricingReportWriter& operator=(const OptionPricingReportWriter&) = delete;
};
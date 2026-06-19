#pragma once
// PayOffFactory.h

#include <map>
#include <string>
#include <memory>
#include "PayOff.h"
#include "ArgList.h"

// Abstract base class for PayOff creators
class PayOffConstructible {
public:
    PayOffConstructible() {}
    virtual ~PayOffConstructible() {}

    // Creates a new PayOff object with given arguments
    virtual std::unique_ptr<PayOff> Create(const ArgumentList& args) const = 0;

 
    // Returns: Unique pointer to cloned creator
    virtual std::unique_ptr<PayOffConstructible> Clone() const = 0;
};

// Singleton factory
class PayOffFactory {
public:
    // Gets the singleton instance
    static PayOffFactory& Instance();

    // Registers a creator for a specific PayOff type
    void RegisterPayOff(const std::string& payOffId, const PayOffConstructible& creator);

    // Creates a PayOff object of specified type
    std::unique_ptr<PayOff> CreatePayOff(const std::string& payOffId, const ArgumentList& args);

    // Clears all registered creators
    void ClearCreators();

private:
    // Private constructor/destructor for singleton pattern
    PayOffFactory() {}
    ~PayOffFactory();

    // Deleted copy constructor and assignment operator
    PayOffFactory(const PayOffFactory&) = delete;
    PayOffFactory& operator=(const PayOffFactory&) = delete;

    // Type alias for creator storage map
    typedef std::map<std::string, std::unique_ptr<PayOffConstructible>> CreatorMap;

    // Map storing registered creators by ID
    CreatorMap creators;
};
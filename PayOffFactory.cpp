// PayOffFactory.cpp 

#include "PayOffFactory.h"
#include <stdexcept>

// Singleton instance accessor
PayOffFactory& PayOffFactory::Instance() {
    static PayOffFactory theFactory;
    return theFactory;
}

// Destructor - cleans up registered creators
PayOffFactory::~PayOffFactory() {
}

// Registers a new PayOff creator
void PayOffFactory::RegisterPayOff(const std::string& payOffId,
    const PayOffConstructible& creator) {
    // Store a clone of the creator in the map
    creators[payOffId] = creator.Clone();
}

// Creates a PayOff object of specified type
std::unique_ptr<PayOff> PayOffFactory::CreatePayOff(const std::string& payOffId,
    const ArgumentList& args) {
    CreatorMap::const_iterator it = creators.find(payOffId);

    // Throw if not found
    if (it == creators.end()) {
        throw std::runtime_error("Unknown PayOff type: " + payOffId);
    }

    // Use the creator to make a new PayOff object
    return it->second->Create(args);
}

// Clears all registered creators
void PayOffFactory::ClearCreators() {
    creators.clear();  // Unique pointers will automatically delete
}

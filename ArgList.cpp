#include "ArgList.h"
#include <stdexcept>

ArgumentList::ArgumentList() {
}

ArgumentList::~ArgumentList() {
}

void ArgumentList::AddParam(const std::string& name, int value) {
    intParams[name] = value;
}

void ArgumentList::AddParam(const std::string& name, double value) {
    doubleParams[name] = value;
}

void ArgumentList::AddParam(const std::string& name, const std::string& value) {
    stringParams[name] = value;
}

bool ArgumentList::HasParam(const std::string& name) const {
    return (intParams.find(name) != intParams.end()) || 
           (doubleParams.find(name) != doubleParams.end()) || 
           (stringParams.find(name) != stringParams.end());
}

int ArgumentList::GetIntParam(const std::string& name) const {
    auto it = intParams.find(name);
    if (it != intParams.end()) {
        return it->second;
    }
    throw std::runtime_error("Integer parameter '" + name + "' not found");
}

double ArgumentList::GetDoubleParam(const std::string& name) const {
    auto it = doubleParams.find(name);
    if (it != doubleParams.end()) {
        return it->second;
    }
    throw std::runtime_error("Double parameter '" + name + "' not found");
}

std::string ArgumentList::GetStringParam(const std::string& name) const {
    auto it = stringParams.find(name);
    if (it != stringParams.end()) {
        return it->second;
    }
    throw std::runtime_error("String parameter '" + name + "' not found");
} 
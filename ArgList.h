#pragma once

#include <map>
#include <string>
#include <vector>


class ArgumentList {
public:
    ArgumentList();
    ~ArgumentList();

    void AddParam(const std::string& name, int value);

    void AddParam(const std::string& name, double value);

    void AddParam(const std::string& name, const std::string& value);

    bool HasParam(const std::string& name) const;

    int GetIntParam(const std::string& name) const;

    double GetDoubleParam(const std::string& name) const;

    std::string GetStringParam(const std::string& name) const;

private:
    std::map<std::string, int> intParams;              // Map  integer parameters
    std::map<std::string, double> doubleParams;        // Map  double parameters
    std::map<std::string, std::string> stringParams;   // Map string parameters
};
#pragma once

#include "TreeObservable.h"
#include "TrinomialTree.h"
#include "RandomTree.h"
#include "PayOffFactory.h"

class ObservableTrinomialTree : public TreeObservable {
public:
    ObservableTrinomialTree(double S0, double K, double r, double sigma, double T, int steps, std::string optionType, std::string id);
    ~ObservableTrinomialTree();
    
    double GetPrice() const override;
    std::string GetID() const override;

private:
    mutable TrinomialTree tree;
    std::string id;
};

class ObservableRandomHighTree : public TreeObservable {
public:
    ObservableRandomHighTree(double S0, double K, double r, double sigma, double T, int steps, std::string optionType, std::string id);
    ~ObservableRandomHighTree();
    
    double GetPrice() const override;
    std::string GetID() const override;

private:
    mutable RandomHighTree tree;
    std::string id;
};

class ObservableRandomLowTree : public TreeObservable {
public:
    ObservableRandomLowTree(double S0, double K, double r, double sigma, double T, int steps, std::string optionType, std::string id);
    ~ObservableRandomLowTree();
    
    double GetPrice() const override;
    std::string GetID() const override;

private:
    mutable RandomLowTree tree;
    std::string id;
};


class ObservableTTCallConstructible : public PayOffConstructible {
public:
    std::unique_ptr<PayOff> Create(const ArgumentList& args) const override;
    std::unique_ptr<PayOffConstructible> Clone() const override;
};

class ObservableTTPutConstructible : public PayOffConstructible {
public:
    std::unique_ptr<PayOff> Create(const ArgumentList& args) const override;
    std::unique_ptr<PayOffConstructible> Clone() const override;
};

class ObservableRTCallHConstructible : public PayOffConstructible {
public:
    std::unique_ptr<PayOff> Create(const ArgumentList& args) const override;
    std::unique_ptr<PayOffConstructible> Clone() const override;
};

class ObservableRTCallLConstructible : public PayOffConstructible {
public:
    std::unique_ptr<PayOff> Create(const ArgumentList& args) const override;
    std::unique_ptr<PayOffConstructible> Clone() const override;
};

class ObservableRTPutHConstructible : public PayOffConstructible {
public:
    std::unique_ptr<PayOff> Create(const ArgumentList& args) const override;
    std::unique_ptr<PayOffConstructible> Clone() const override;
};

class ObservableRTPutLConstructible : public PayOffConstructible {
public:
    std::unique_ptr<PayOff> Create(const ArgumentList& args) const override;
    std::unique_ptr<PayOffConstructible> Clone() const override;
}; 
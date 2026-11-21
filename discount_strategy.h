#pragma once

#include <string>

class Order;

class DiscountStrategy {
public:
    virtual ~DiscountStrategy() = default;

    virtual void apply(Order& order) const = 0;
    virtual std::string getName() const = 0;
};
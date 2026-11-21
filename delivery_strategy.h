#pragma once

#include <memory>
#include <string>

class Order;

class DeliveryStrategy {
public:
    virtual ~DeliveryStrategy() = default;

    virtual std::unique_ptr<DeliveryStrategy> clone() const = 0;
    virtual double getCost(const Order& order) const = 0;
    virtual std::string getEstimatedTime() const = 0;
    virtual bool isAvailable(const Order& order) const = 0;
    virtual double getMaxWeight() const = 0;
    virtual std::string getName() const = 0;
};
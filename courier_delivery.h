#pragma once

#include "delivery_strategy.h"

class CourierDelivery final : public DeliveryStrategy {
public:
    std::unique_ptr<DeliveryStrategy> clone() const override;
    double getCost(const Order& order) const override;
    std::string getEstimatedTime() const override;
    bool isAvailable(const Order& order) const override;
    double getMaxWeight() const override;
    std::string getName() const override;
};
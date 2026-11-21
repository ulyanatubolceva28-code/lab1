#pragma once

#include "discount_strategy.h"

class FreeDeliveryDiscount final : public DiscountStrategy {
public:
    void apply(Order& order) const override;
    std::string getName() const override;
};
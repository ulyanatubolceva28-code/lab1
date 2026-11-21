#pragma once

#include "discount_strategy.h"

class PercentDiscount final : public DiscountStrategy {
public:
    void apply(Order& order) const override;
    std::string getName() const override;
};
#pragma once

#include "discount_strategy.h"
#include "order_product.h"

class GiftDiscount final : public DiscountStrategy {
public:
    GiftDiscount();
    explicit GiftDiscount(lab2::Product gift);

    void apply(Order& order) const override;
    std::string getName() const override;

private:
    lab2::Product gift_;
};
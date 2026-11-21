#pragma once

#include "delivery_strategy.h"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <unordered_map>

class DeliveryProxy final : public DeliveryStrategy {
public:
    explicit DeliveryProxy(std::shared_ptr<DeliveryStrategy> realDelivery);

    std::unique_ptr<DeliveryStrategy> clone() const override;
    double getCost(const Order& order) const override;
    std::string getEstimatedTime() const override;
    bool isAvailable(const Order& order) const override;
    double getMaxWeight() const override;
    std::string getName() const override;

private:
    struct CacheEntry {
        std::uint64_t revision = 0;
        bool availabilityKnown = false;
        bool available = false;
        bool costKnown = false;
        double cost = 0.0;
    };

    CacheEntry& entryFor(const Order& order) const;
    bool ensureAvailable(const Order& order) const;

    static constexpr std::size_t CacheLimit = 256;

    std::shared_ptr<DeliveryStrategy> realDelivery_;
    mutable std::unordered_map<std::uint64_t, CacheEntry> cache_;
};
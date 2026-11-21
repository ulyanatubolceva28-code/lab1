#pragma once

#include "order_status.h"

#include <chrono>
#include <string>

struct OrderEvent {
    int orderId;
    std::string clientId;
    OrderStatus oldStatus;
    OrderStatus newStatus;
    std::chrono::system_clock::time_point occurredAt;
    double amount;
};
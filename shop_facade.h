#pragma once

#include <memory>
#include <string>
#include <utility>
#include <vector>

class ShopMediator;

// Фасад (Facade): единый прикладной вход для всех действий пользователя.
// Только делегирует посреднику/подсистемам — не дублирует цены, скидки
// и расчёт доставки. Команды (Command) выполняются только через фасад.
class ShopFacade {
public:
    ShopFacade();
    // Деструктор объявлен здесь и определён в .cpp, где ShopMediator
    // — полный тип (требование std::unique_ptr).
    ~ShopFacade();

    // --- Товары ---
    std::string addProduct(
        const std::string& typeName,
        const std::string& name,
        double price,
        int quantity
    );
    std::string changePrice(int productId, double newPrice);
    std::string changeQuantity(int productId, int delta);
    std::string removeProduct(int productId);
    std::string transferProduct(
        int productId,
        const std::string& fromWarehouse,
        const std::string& toWarehouse
    );
    std::string showProducts();

    // --- Заказы ---
    std::string createOrder(
        const std::string& clientId,
        const std::string& region,
        const std::vector<std::pair<int, int>>& lines,
        const std::string& deliveryName
    );
    std::string confirmPayment(int orderId);
    std::string shipOrder(int orderId);
    std::string confirmDelivery(int orderId);
    std::string cancelOrder(int orderId);
    std::string applyPromotion(int orderId, const std::string& promoName);
    std::string showOrders();
    std::string showOrder(int orderId);
    std::string showStatistics();
    std::string showSettings();
    std::string helpText() const;

private:
    std::unique_ptr<ShopMediator> mediator_;
};

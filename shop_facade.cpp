#include "shop_facade.h"

#include "shop_mediator.h"

#include "order.h"

#include <sstream>

ShopFacade::ShopFacade()
    : mediator_(
          std::make_unique<ShopMediator>("главный", "филиал", std::size_t{5})
      ) {
}

ShopFacade::~ShopFacade() = default;

// --- Товары ---

std::string ShopFacade::addProduct(
    const std::string& typeName,
    const std::string& name,
    double price,
    int quantity
) {
    std::ostringstream out;

    const int id = mediator_->addProduct(typeName, name, price, quantity);

    out << "Готово: создана позиция #" << id << " ('" << name << "')";

    return out.str();
}

std::string ShopFacade::changePrice(int productId, double newPrice) {
    mediator_->changePrice(productId, newPrice);
    return "Готово: цена позиции #" + std::to_string(productId) + " изменена";
}

std::string ShopFacade::changeQuantity(int productId, int delta) {
    mediator_->changeQuantity(productId, delta);
    return "Готово: остаток позиции #" + std::to_string(productId) + " изменён";
}

std::string ShopFacade::removeProduct(int productId) {
    mediator_->removeProduct(productId);
    return "Готово: позиция #" + std::to_string(productId) + " удалена";
}

std::string ShopFacade::transferProduct(
    int productId,
    const std::string& fromWarehouse,
    const std::string& toWarehouse
) {
    mediator_->transferProduct(productId, fromWarehouse, toWarehouse);
    return "Готово: позиция #" + std::to_string(productId) + " перенесена";
}

std::string ShopFacade::showProducts() {
    mediator_->printCatalog();
    return "Готово: выведен каталог";
}

// --- Заказы ---

std::string ShopFacade::createOrder(
    const std::string& clientId,
    const std::string& region,
    const std::vector<std::pair<int, int>>& lines,
    const std::string& deliveryName
) {
    auto order = mediator_->createOrder(clientId, region, lines, deliveryName);

    std::ostringstream out;
    out << "Готово: создан заказ #" << order->getId()
        << " для клиента '" << clientId << "'";

    return out.str();
}

std::string ShopFacade::confirmPayment(int orderId) {
    return mediator_->confirmPayment(orderId);
}

std::string ShopFacade::shipOrder(int orderId) {
    return mediator_->shipOrder(orderId);
}

std::string ShopFacade::confirmDelivery(int orderId) {
    return mediator_->confirmDelivery(orderId);
}

std::string ShopFacade::cancelOrder(int orderId) {
    return mediator_->cancelOrder(orderId);
}

std::string ShopFacade::applyPromotion(int orderId, const std::string& promoName) {
    return mediator_->applyPromotion(orderId, promoName);
}

std::string ShopFacade::showOrders() {
    mediator_->printOrders();
    return "Готово: выведен список заказов";
}

std::string ShopFacade::showOrder(int orderId) {
    mediator_->printOrder(orderId);
    return "Готово: выведен заказ #" + std::to_string(orderId);
}

std::string ShopFacade::showStatistics() {
    mediator_->printStatistics();
    return "Готово: выведена статистика";
}

std::string ShopFacade::showSettings() {
    mediator_->printSettings();
    return "Готово: выведены настройки";
}

std::string ShopFacade::helpText() const {
    return
        "=== Грамматика команд ===\n"
        "Товары (склад №1):\n"
        "  add product <Тип> \"<Название>\" <Цена> <Кол-во>\n"
        "      Тип: Smartphone | Laptop | TShirt | Jacket | Milk | Bread.\n"
        "      Масса единицы и атрибуты типа (гарантия, ОС, материал и т.д.)\n"
        "      назначаются фабрикой №1 по умолчанию.\n"
        "      Цена — в рублях с копейками (например 1000.00).\n"
        "  change price <ID> <Новая цена>       — изменить каталоговую цену\n"
        "  change quantity <ID> <+/-дельта>     — изменить остаток (целая дельта)\n"
        "  transfer product <ID> <Откуда> <Куда> — перенос между складами\n"
        "      (имена складов: главный, филиал)\n"
        "  remove product <ID>                  — удалить позицию\n"
        "  show products                        — обзор обоих складов\n"
        "Заказы (№2):\n"
        "  create order \"<Клиент>\" <Регион> <ID>:<Кол-во> ... <courier|pickup|post>\n"
        "      Пример: create order \"Покупатель\" Москва 1:2 courier\n"
        "      Строк заказа может быть несколько: 1:2 3:1. Заказ создаётся\n"
        "      в статусе pending — оплата и отправка выполняются отдельно.\n"
        "  confirm payment <ID заказа>          — подтвердить оплату\n"
        "  ship order <ID заказа>               — отправить заказ\n"
        "  confirm delivery <ID заказа>         — подтвердить доставку\n"
        "  cancel order <ID заказа>             — отменить заказ до отправки\n"
        "  apply promo <ID заказа> <percent|cashback|gift|freedelivery>\n"
        "      — применить существующую акцию №2 (только до оплаты)\n"
        "  show orders                          — список заказов\n"
        "  show order <ID заказа>               — полная карточка заказа\n"
        "Информация:\n"
        "  show statistics                      — статистика и оборот\n"
        "  show settings                        — склады, лимиты, доставки, регионы\n"
        "  demo lab1                            — прежние сценарии склада №1\n"
        "  demo lab2                            — прежние сценарии заказов №2\n"
        "  exit                                 — выход";
}

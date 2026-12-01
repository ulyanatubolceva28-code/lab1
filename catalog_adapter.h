#pragma once

#include <memory>
#include <string>
#include <vector>

class Product;

// Мост между пользовательским вводом работы №3 и фабрикой №1.
// Создаёт позицию каталога по имени типа, подставляя документированные
// значения по умолчанию для атрибутов, которых нет в команде
// (масса единицы, гарантия, материал, срок годности и т.п.).
// Дефолтная масса — осмысленная для типа, а не ноль.
std::unique_ptr<Product> createCatalogProduct(
    const std::string& typeName,
    const std::string& name,
    double price,
    int quantity,
    std::string& categoryOut,
    double& unitWeightOut
);

// Имена поддерживаемых типов (для help и сообщений об ошибках).
std::vector<std::string> catalogTypeNames();

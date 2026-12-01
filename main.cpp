#include "input_chain.h"
#include "shop_commands.h"
#include "shop_facade.h"

#include <cctype>
#include <exception>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace {

std::string lowerCopy(const std::string& value) {
    std::string result = value;

    for (char& ch : result) {
        ch = static_cast<char>(
            std::tolower(static_cast<unsigned char>(ch))
        );
    }

    return result;
}

}

int main() {
    // Фасад собирает систему: склады №1, сервис заказов №2 (менеджер +
    // логирующий прокси), доставки №2 под кеширующим прокси.
    ShopFacade facade;

    // Цепочка обязанностей: товары → заказы → информация → неизвестные.
    const auto productHandler = std::make_shared<ProductCommandHandler>(facade);
    const auto orderHandler = std::make_shared<OrderCommandHandler>(facade);
    const auto infoHandler = std::make_shared<InfoCommandHandler>(facade);
    const auto unknownHandler = std::make_shared<UnknownCommandHandler>();

    productHandler->setNext(orderHandler);
    orderHandler->setNext(infoHandler);
    infoHandler->setNext(unknownHandler);

    std::cout
        << "=== Интернет-магазин и склад: лабораторная работа №3 ===\n"
        << "Интеграция склада №1 и заказов/акций/доставки №2 через\n"
        << "паттерны Facade, Mediator, Command, Chain of Responsibility.\n\n"
        << facade.helpText() << '\n'
        << "Введите команду (или exit для выхода).\n";

    std::string line;

    while (true) {
        std::cout << "\n> " << std::flush;

        if (!std::getline(std::cin, line)) {
            std::cout << '\n';
            break;
        }

        // Пропускаем пустые строки и строки-комментарии.
        std::size_t firstChar = line.find_first_not_of(" \t\r\n");

        if (firstChar == std::string::npos || line[firstChar] == '#') {
            continue;
        }

        try {
            const std::vector<std::string> tokens = tokenizeInput(line);

            if (!tokens.empty()) {
                const std::string keyword = lowerCopy(tokens[0]);

                if (keyword == "exit" || keyword == "quit" || keyword == "q") {
                    std::cout << "Работа завершена.\n";
                    break;
                }
            }

            productHandler->handle(tokens);
        } catch (const std::exception& exception) {
            // Понятная ошибка без частично выполненной операции:
            // координатор не оставляет частичных изменений.
            std::cout << "Ошибка: " << exception.what() << '\n';
        }
    }

    return 0;
}

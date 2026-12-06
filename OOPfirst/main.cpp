//
//  main.cpp
//  OOPfirst
//
//  Created by Анастасия Калегина on 31.10.2026.
//

#include <iostream>
#include "Warehouse.h"
#include "Factory.h"
#include <stdexcept>

int main() {
    setlocale(LC_ALL, "Russian");

    try {
        std::cout << "=== 1: Создание 6 типов товаров и обход ===" << std::endl;
        Warehouse mainWarehouse(10);
        
        SmartphoneFactory smFactory;
        LaptopFactory lapFactory;
        TShirtFactory tshirtFactory;
        JacketFactory jackFactory;
        MilkFactory milkFactory;
        BreadFactory breadFactory;

        mainWarehouse.addProduct(smFactory.createProduct(50000, 5, 0.2));
        mainWarehouse.addProduct(lapFactory.createProduct(80000, 3, 1.5));
        mainWarehouse.addProduct(tshirtFactory.createProduct(2000, 10, 0.3));
        mainWarehouse.addProduct(jackFactory.createProduct(10000, 4, 0.8));
        mainWarehouse.addProduct(milkFactory.createProduct(200, 50, 1.0));
        mainWarehouse.addProduct(breadFactory.createProduct(100, 20, 0.5));

        for (auto it = mainWarehouse.begin(); it != mainWarehouse.end(); ++it) {
            std::cout << "ID: " << it->getId() << " | " << it->getName()
                      << " | Цена: " << it->getPrice().getValue() << " коп. | Кол-во: " << it->getQuantity().getValue() << std::endl;
        }

        std::cout << "\n=== 2: Два независимых обхода ===" << std::endl;
        auto it1 = mainWarehouse.begin();
        auto it2 = mainWarehouse.begin();
        ++it1; ++it1;
        std::cout << "Итератор 1 (сдвинут на 2): " << (*it1)->getName() << std::endl;
        std::cout << "Итератор 2 (в начале): " << (*it2)->getName() << std::endl;

        std::cout << "\n=== 3: Копирование (глубокая копия) ===" << std::endl;
        Warehouse copyWarehouse = mainWarehouse;
        copyWarehouse.findById(1)->changeQuantity(-2);
        std::cout << "Оригинал ID 1: " << mainWarehouse.findById(1)->getQuantity().getValue() << " шт." << std::endl;
        std::cout << "Копия ID 1: " << copyWarehouse.findById(1)->getQuantity().getValue() << " шт. (независимы)" << std::endl;

        std::cout << "\n=== 4: Перенос товара ===" << std::endl;
        Warehouse destWarehouse(2);
        
        mainWarehouse.transferProduct(3, destWarehouse);
        std::cout << "Успешно перенесен ID 3 (Футболка)." << std::endl;
        mainWarehouse.transferProduct(4, destWarehouse);
        std::cout << "Успешно перенесен ID 4 (Куртка)." << std::endl;
        
        try {
            mainWarehouse.transferProduct(5, destWarehouse);
        } catch (const std::exception& e) {
            std::cout << "[ОТКАЗ ПЕРЕНОСА] " << e.what() << std::endl;
            std::cout << "(Товар остался на исходном складе)" << std::endl;
        }

        std::cout << "\n=== 5: Поиск и удаление ===" << std::endl;
        auto electronics = mainWarehouse.findByCategory("electronics");
        std::cout << "Найдено электроники: " << electronics.size() << std::endl;
        
        bool removed = mainWarehouse.removeById(2);
        std::cout << "Удаление ID 2: " << (removed ? "Успешно" : "Не найден") << std::endl;
        bool removedAgain = mainWarehouse.removeById(2);
        std::cout << "Повторное удаление ID 2: " << (removedAgain ? "Успешно" : "Не найден") << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "КРИТИЧЕСКАЯ ОШИБКА: " << e.what() << std::endl;
    }

    std::cout << "\n=== 6: Проверка ошибок ===" << std::endl;
    try {
        Price badPrice(-100);
    } catch (const std::exception& e) {
        std::cout << "[Валидация цены] " << e.what() << std::endl;
    }

    try {
        Warehouse smallWh(1);
        smallWh.addProduct(std::make_unique<Milk>(100, 5, 1.0));
        smallWh.addProduct(std::make_unique<Bread>(50, 10, 0.5));
    } catch (const std::exception& e) {
        std::cout << "[Лимит склада] " << e.what() << std::endl;
    }

    try {
        Warehouse emptyWh(5);
        std::cout << "Обход пустого склада: ";
        for (auto it = emptyWh.begin(); it != emptyWh.end(); ++it) std::cout << "Товар ";
        std::cout << "(пусто)" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "[Ошибка] " << e.what() << std::endl;
    }

    return 0;
}

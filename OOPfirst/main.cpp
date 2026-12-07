//
//  main.cpp
//  OOPfirst
//
//  Created by Анастасия Калегина on 31.10.2026.
//
#include <iostream>
#include "Warehouse.h"
#include "Factory.h"
#include "OrderManager.h"
#include "DeliveryProxy.h"
#include <stdexcept>

class ConsoleObserver : public OrderObserver {
public:
    void onStatusChanged(int orderId, OrderStatus oldStatus, OrderStatus newStatus) override {
        std::cout << "[OBSERVER] Заказ #" << orderId
                  << " изменил статус: " << static_cast<int>(oldStatus)
                  << " -> " << static_cast<int>(newStatus) << std::endl;
    }
};

int main() {
    setlocale(LC_ALL, "Russian");

    std::cout << "=== ЛР1: ТЕСТИРОВАНИЕ СКЛАДА ===" << std::endl;
    try {
        Warehouse mainWarehouse(10);
        SmartphoneFactory smFactory;
        mainWarehouse.addProduct(smFactory.createProduct(50000, 5, 0.2));
        
        Warehouse copyWarehouse = mainWarehouse;
        copyWarehouse.findById(1)->changeQuantity(-2);
        std::cout << "Оригинал ID 1: " << mainWarehouse.findById(1)->getQuantity().getValue() << " шт." << std::endl;
        std::cout << "Копия ID 1: " << copyWarehouse.findById(1)->getQuantity().getValue() << " шт. (независимы)" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Ошибка ЛР1: " << e.what() << std::endl;
    }

    std::cout << "\n=== ЛР2: ТЕСТИРОВАНИЕ ЗАКАЗОВ ===" << std::endl;
    OrderManager manager;
    ConsoleObserver observer;

    try {
        std::cout << "--- 1. Создание заказа ---" << std::endl;
        Order* order = manager.createOrder("Иван");
        order->addObserver(&observer);

        SmartphoneFactory smFactory;
        MilkFactory milkFactory;
        
        order->addItem(smFactory.createProduct(50000, 1, 0.2), 1); // 500 руб, 0.2 кг
        order->addItem(milkFactory.createProduct(200, 2, 1.0), 2);  // 4 руб, 2 кг
        std::cout << *order << std::endl;

        std::cout << "\n--- 2. Тест Прокси (Кеш) ---" << std::endl;
        auto proxy = std::make_unique<DeliveryProxy>(std::make_unique<CourierDelivery>());
        order->setDelivery(std::move(proxy));
        
        std::cout << "Первый запрос цены доставки:" << std::endl;
        order->recalculate();
        
        std::cout << "Второй запрос (должен быть кеш):" << std::endl;
        order->recalculate();

        std::cout << "\n--- 3. Тест акций ---" << std::endl;
        order->applyDiscount(std::make_unique<PercentageDiscount>(10)); // Скидка 10%
        order->applyDiscount(std::make_unique<CashbackDiscount>(5));    // Кэшбэк 5%
        order->applyDiscount(std::make_unique<FreeDeliveryDiscount>()); // Бесплатная доставка
        std::cout << "С акциями: " << *order << " | Кэшбэк: " << order->getCashback().getValue() / 100.0 << " руб." << std::endl;

        std::cout << "\n--- 4. Жизненный цикл (Observer) ---" << std::endl;
        order->setStatus(OrderStatus::PAID);    // Observer сработает
        order->setStatus(OrderStatus::PAID);    // Observer НЕ сработает (повтор)
        order->setStatus(OrderStatus::SHIPPED);
        std::cout << "Оборот магазина: " << manager.getTurnover().getValue() / 100.0 << " руб." << std::endl;

        std::cout << "\n--- 5. Отказ доставки (вес > 20 кг) ---" << std::endl;
        Order* heavyOrder = manager.createOrder("Петр");
        heavyOrder->addItem(milkFactory.createProduct(100, 25, 1.0), 25); // 25 кг
        auto postProxy = std::make_unique<DeliveryProxy>(std::make_unique<PostDelivery>());
        heavyOrder->setDelivery(std::move(postProxy));
        
        try {
            heavyOrder->recalculate();
        } catch (const std::exception& e) {
            std::cout << "[ПЕРЕХВАЧЕНО] " << e.what() << std::endl;
        }

    } catch (const std::exception& e) {
        std::cerr << "КРИТИЧЕСКАЯ ОШИБКА ЛР2: " << e.what() << std::endl;
    }

    return 0;
}

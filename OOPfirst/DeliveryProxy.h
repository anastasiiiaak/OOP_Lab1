//
//  DeliveryProxy.h
//  OOPfirst
//
//  Created by Анастасия Калегина on 07.12.2026.
//

#pragma once
#include <iostream>
#include <map>
#include "Delivery.h"
#include "Order.h"

class DeliveryProxy : public Delivery {
    std::unique_ptr<Delivery> realDelivery_;
    std::map<std::string, Price> cache_;
public:
    DeliveryProxy(std::unique_ptr<Delivery> delivery) : realDelivery_(std::move(delivery)) {}

    Price getCost(const Order& order) const override {
        // 1. Проверка доступности
        if (!realDelivery_->isAvailable(order)) {
            std::cout << "[LOG PROXY] Отказ: " << realDelivery_->getName() << " недоступен (вес " << order.getTotalWeight() << " кг)\n";
            throw std::runtime_error("Доставка недоступна");
        }

        // 2. Ключ кеша (Имя + Вес)
        std::string key = realDelivery_->getName() + "_" + std::to_string(static_cast<int>(order.getTotalWeight() * 100));

        // 3. Проверка кеша
        if (cache_.count(key)) {
            std::cout << "[LOG PROXY] Cache hit: " << key << "\n";
            return cache_.at(key);
        }

        // 4. Расчет
        std::cout << "[LOG PROXY] Расчет: " << key << "\n";
        Price cost = realDelivery_->getCost(order);
        cache_[key] = cost;
        return cost;
    }

    bool isAvailable(const Order& order) const override { return realDelivery_->isAvailable(order); }
    std::string getName() const override { return realDelivery_->getName() + " (Proxy)"; }
};

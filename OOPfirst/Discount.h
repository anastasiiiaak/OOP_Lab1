//
//  Discount.h
//  OOPfirst
//
//  Created by Анастасия Калегина on 07.12.2026.
//

#pragma once
#include <string>
#include "Order.h"

class Order;

class DiscountStrategy {
public:
    virtual ~DiscountStrategy() = default;
    virtual std::string getName() const = 0;
    virtual void apply(Order& order) const = 0;
};

// 1. Процентная скидка
class PercentageDiscount : public DiscountStrategy {
    int percent_;
public:
    PercentageDiscount(int percent) : percent_(percent) {}
    std::string getName() const override { return "Скидка " + std::to_string(percent_) + "%"; }
    void apply(Order& order) const override {
        int current = order.getTotalPrice().getValue();
        int newPrice = current - (current * percent_ / 100);
        order.setGoodsPrice(Price(newPrice));
    }
};

// 2. Кэшбэк
class CashbackDiscount : public DiscountStrategy {
    int percent_;
public:
    CashbackDiscount(int percent) : percent_(percent) {}
    std::string getName() const override { return "Кэшбэк " + std::to_string(percent_) + "%"; }
    void apply(Order& order) const override {
        int current = order.getTotalPrice().getValue();
        order.setCashback(Price(current * percent_ / 100));
    }
};

// 3. Бесплатная доставка
class FreeDeliveryDiscount : public DiscountStrategy {
public:
    std::string getName() const override { return "Бесплатная доставка"; }
    void apply(Order& order) const override {
        order.setDeliveryCost(Price(0));
    }
};

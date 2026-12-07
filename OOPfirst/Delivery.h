//
//  Delivery.h
//  OOPfirst
//
//  Created by Анастасия Калегина on 07.12.2026.
//

#pragma once
#include <string>
#include <stdexcept>
#include "Attributes.h"

class Order; // Предварительное объявление

class Delivery {
public:
    virtual ~Delivery() = default;
    virtual Price getCost(const Order& order) const = 0;
    virtual bool isAvailable(const Order& order) const = 0;
    virtual std::string getName() const = 0;
};

class CourierDelivery : public Delivery {
public:
    Price getCost(const Order& order) const override { return Price(50000); } // 500 руб
    bool isAvailable(const Order& order) const override { return order.getTotalWeight() <= 20.0; }
    std::string getName() const override { return "Курьер"; }
};

class PickupDelivery : public Delivery {
public:
    Price getCost(const Order& order) const override { return Price(0); }
    bool isAvailable(const Order& order) const override { return true; }
    std::string getName() const override { return "Самовывоз"; }
};

class PostDelivery : public Delivery {
public:
    Price getCost(const Order& order) const override { return Price(20000); } // 200 руб
    bool isAvailable(const Order& order) const override { return order.getTotalWeight() <= 10.0; }
    std::string getName() const override { return "Почта"; }
};

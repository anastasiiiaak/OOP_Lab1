//
//  Order.h
//  OOPfirst
//
//  Created by Анастасия Калегина on 07.12.2026.
//
#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include "Product.h"
#include "Delivery.h"
#include "Discount.h"

enum class OrderStatus { PENDING, PAID, SHIPPED, DELIVERED, CANCELLED };

// Паттерн Наблюдатель (Observer)
class OrderObserver {
public:
    virtual ~OrderObserver() = default;
    virtual void onStatusChanged(int orderId, OrderStatus oldStatus, OrderStatus newStatus) = 0;
};

// Строка заказа (хранит снимок товара)
class OrderItem {
public:
    std::unique_ptr<Product> productSnapshot;
    int quantity;

    OrderItem(std::unique_ptr<Product> prod, int qty)
        : productSnapshot(std::move(prod)), quantity(qty) {}

    int getTotalPrice() const { return productSnapshot->getPrice().getValue() * quantity; }
    double getTotalWeight() const { return productSnapshot->getWeight().getValue() * quantity; }
};

// Сам Заказ
class Order {
    int id_;
    std::string client_;
    OrderStatus status_;
    std::vector<std::unique_ptr<OrderItem>> items_;
    
    std::unique_ptr<Delivery> delivery_;
    std::vector<std::unique_ptr<DiscountStrategy>> discounts_;
    
    Price totalGoodsPrice_{0};
    Price deliveryCost_{0};
    Price cashback_{0};
    Price paidAmount_{0};
    bool isPaid_ = false;

    std::vector<OrderObserver*> observers_;

public:
    Order(int id, std::string client) : id_(id), client_(std::move(client)), status_(OrderStatus::PENDING) {}

    int getId() const { return id_; }
    std::string getClient() const { return client_; }
    OrderStatus getStatus() const { return status_; }
    Price getPaidAmount() const { return paidAmount_; }
    Price getCashback() const { return cashback_; }

    // --- Операции взаимодействия ---
    void addItem(std::unique_ptr<Product> prod, int qty) {
        items_.push_back(std::make_unique<OrderItem>(std::move(prod), qty));
        recalculate();
    }

    void applyDiscount(std::unique_ptr<DiscountStrategy> discount) {
        discounts_.push_back(std::move(discount));
        recalculate();
    }

    void setDelivery(std::unique_ptr<Delivery> delivery) {
        delivery_ = std::move(delivery);
        recalculate();
    }

    // --- Наблюдатель ---
    void addObserver(OrderObserver* obs) { observers_.push_back(obs); }
    void removeObserver(OrderObserver* obs) {
        observers_.erase(std::remove(observers_.begin(), observers_.end(), obs), observers_.end());
    }

    void setStatus(OrderStatus newStatus) {
        if (status_ == newStatus) return; // Уведомляем только о РЕАЛЬНОМ изменении
        OrderStatus old = status_;
        status_ = newStatus;
        
        if (newStatus == OrderStatus::PAID && !isPaid_) {
            isPaid_ = true;
            paidAmount_ = getTotalPrice();
        }
        for (auto obs : observers_) obs->onStatusChanged(id_, old, newStatus);
    }

    // --- Пересчет ---
    void recalculate() {
        int goodsSum = 0;
        for (const auto& item : items_) goodsSum += item->getTotalPrice();
        totalGoodsPrice_ = Price(goodsSum);
        cashback_ = Price(0); // Сбрасываем кэшбэк, чтобы не начислить дважды

        if (delivery_) {
            try {
                deliveryCost_ = delivery_->getCost(*this);
            } catch (...) { deliveryCost_ = Price(0); }
        } else deliveryCost_ = Price(0);

        for (const auto& d : discounts_) {
            d->apply(*this);
        }
    }

    // Сеттеры для скидок
    void setGoodsPrice(Price p) { totalGoodsPrice_ = p; }
    void setDeliveryCost(Price p) { deliveryCost_ = p; }
    void setCashback(Price p) { cashback_ = p; }

    Price getTotalPrice() const { return Price(totalGoodsPrice_.getValue() + deliveryCost_.getValue()); }
    double getTotalWeight() const {
        double w = 0;
        for (const auto& item : items_) w += item->getTotalWeight();
        return w;
    }

    friend std::ostream& operator<<(std::ostream& os, const Order& order) {
        os << "Заказ #" << order.id_ << " (" << order.client_ << ") "
           << "| Статус: " << static_cast<int>(order.status_)
           << " | Товары: " << order.totalGoodsPrice_.getValue() / 100.0 << " руб."
           << " | Доставка: " << order.deliveryCost_.getValue() / 100.0 << " руб."
           << " | ИТОГО: " << order.getTotalPrice().getValue() / 100.0 << " руб.";
        return os;
    }
};

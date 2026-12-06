//
//  Factory.h
//  OOPfirst
//
//  Created by Анастасия Калегина on 31.10.2026.
//

#pragma once
#include "Product.h"

class ProductFactory {
public:
    virtual ~ProductFactory() = default;
    virtual std::unique_ptr<Product> createProduct(int price, int quantity, double weight) const = 0;
};

class SmartphoneFactory : public ProductFactory {
public:
    std::unique_ptr<Product> createProduct(int price, int quantity, double weight) const override {
        return std::make_unique<Smartphone>(price, quantity, weight);
    }
};

class LaptopFactory : public ProductFactory {
public:
    std::unique_ptr<Product> createProduct(int price, int quantity, double weight) const override {
        return std::make_unique<Laptop>(price, quantity, weight);
    }
};

class TShirtFactory : public ProductFactory {
public:
    std::unique_ptr<Product> createProduct(int price, int quantity, double weight) const override {
        return std::make_unique<TShirt>(price, quantity, weight);
    }
};

class JacketFactory : public ProductFactory {
public:
    std::unique_ptr<Product> createProduct(int price, int quantity, double weight) const override {
        return std::make_unique<Jacket>(price, quantity, weight);
    }
};

class MilkFactory : public ProductFactory {
public:
    std::unique_ptr<Product> createProduct(int price, int quantity, double weight) const override {
        return std::make_unique<Milk>(price, quantity, weight);
    }
};

class BreadFactory : public ProductFactory {
public:
    std::unique_ptr<Product> createProduct(int price, int quantity, double weight) const override {
        return std::make_unique<Bread>(price, quantity, weight);
    }
};

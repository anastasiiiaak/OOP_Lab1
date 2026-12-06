//
//  Attributes.h
//  OOPfirst
//
//  Created by Анастасия Калегина on 31.10.2026.
//
#pragma once
#include <stdexcept>

class Price {
    int value_;
public:
    Price(int val) : value_(val) { if (val < 0) throw std::invalid_argument("Цена не может быть отрицательной"); }
    int getValue() const { return value_; }
    void setValue(int newVal) {
        if (newVal < 0) throw std::invalid_argument("Цена не может быть отрицательной");
        value_ = newVal;
    }
};

class Quantity {
    int value_;
public:
    Quantity(int val) : value_(val) { if (val < 0) throw std::invalid_argument("Количество не может быть отрицательным"); }
    int getValue() const { return value_; }
    void setValue(int newVal) {
        if (newVal < 0) throw std::invalid_argument("Количество не может быть отрицательным");
        value_ = newVal;
    }
    void change(int delta) {
        if (value_ + delta < 0) throw std::invalid_argument("Количество не может стать отрицательным");
        value_ += delta;
    }
};

class Weight {
    double value_;
public:
    Weight(double val) : value_(val) { if (val < 0) throw std::invalid_argument("Вес не может быть отрицательным"); }
    double getValue() const { return value_; }
    void setValue(double newVal) {
        if (newVal < 0) throw std::invalid_argument("Вес не может быть отрицательным");
        value_ = newVal;
    }
};

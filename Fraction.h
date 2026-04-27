#pragma once
#include "DigitString.h"

// 1. ВІДКРИТЕ УСПАДКОВУВАННЯ (Public Inheritance)
class Fraction : public DigitString {
protected:
    unsigned short fractionalPart; // Беззнакове коротке ціле для дробової частини

public:
    Fraction();
    Fraction(const std::string& str) throw(FormatException);
    Fraction(const Fraction& other);

    void setFractional(unsigned short frac);
    unsigned short getFractional() const;

    // Зручний метод для отримання повного числа як double
    double toDouble() const;

    Fraction& operator=(const Fraction& other);
    operator std::string() const;

    // Арифметика для дробів
    friend Fraction operator+(const Fraction& a, const Fraction& b);
    friend Fraction operator-(const Fraction& a, const Fraction& b);
    friend Fraction operator*(const Fraction& a, const Fraction& b);

    friend std::istream& operator>>(std::istream& in, Fraction& obj) throw(FormatException, std::bad_exception);
    friend std::ostream& operator<<(std::ostream& out, const Fraction& obj);
};

// 2. ЗАКРИТЕ УСПАДКОВУВАННЯ (Private Inheritance) - Демонстрація
class FractionPrivate : private DigitString {
private:
    unsigned short fractionalPart;
public:
    FractionPrivate(const std::string& str) throw(FormatException) : DigitString(str) {
        fractionalPart = 0; // Спрощена логіка для демонстрації
    }

    // Ми змушені власноруч відкривати методи батька, якщо хочемо дати до них доступ
    using DigitString::getDigits;

    void displayPriv() const {
        std::cout << "Private Inheritance -> " << digits << "." << fractionalPart << std::endl;
    }
};
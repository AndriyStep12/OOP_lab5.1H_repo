#pragma once
#include <string>
#include <iostream>
#include "Exceptions.h"

class DigitString {
protected:
    std::string digits; // Рядок із цифрами (може містити '-' на початку)

    // Допоміжний метод для перевірки, чи рядок є числом
    bool isValidNumber(const std::string& str) const;

public:
    DigitString();
    DigitString(const std::string& str) throw(FormatException);
    DigitString(const DigitString& other);

    std::string getDigits() const;
    void setDigits(const std::string& str) throw(FormatException);

    // Перетворення у long long для математики
    long long toValue() const;

    // Перевантаження операцій (як методи класу)
    DigitString& operator=(const DigitString& other);
    operator std::string() const;

    DigitString& operator++() throw(FormatException);       // Префікс
    DigitString operator++(int) throw(FormatException);     // Постфікс
    DigitString& operator--() throw(FormatException);
    DigitString operator--(int) throw(FormatException);

    // Бінарні арифметичні операції (Зовнішні дружні функції за правилом лаби)
    friend DigitString operator+(const DigitString& a, const DigitString& b);
    friend DigitString operator-(const DigitString& a, const DigitString& b);
    friend DigitString operator*(const DigitString& a, const DigitString& b);
    friend DigitString operator/(const DigitString& a, const DigitString& b) throw(MathException*);
    friend DigitString operator%(const DigitString& a, const DigitString& b) throw(MathException*);

    // Операції порівняння (Зовнішні дружні)
    friend bool operator==(const DigitString& a, const DigitString& b);
    friend bool operator<(const DigitString& a, const DigitString& b);

    // Введення/Виведення
    friend std::istream& operator>>(std::istream& in, DigitString& obj) throw(FormatException, std::bad_exception);
    friend std::ostream& operator<<(std::ostream& out, const DigitString& obj);
};
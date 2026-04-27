#include "Fraction.h"
#include <sstream>
#include <cmath>

// ==================== DIGIT STRING ====================

bool DigitString::isValidNumber(const std::string& str) const {
    if (str.empty()) return false;
    size_t start = (str[0] == '-') ? 1 : 0;
    if (start == 1 && str.length() == 1) return false; // Тільки мінус - це помилка
    for (size_t i = start; i < str.length(); ++i) {
        if (!isdigit(str[i])) return false;
    }
    return true;
}

DigitString::DigitString() : digits("0") {}

DigitString::DigitString(const std::string& str) throw(FormatException) {
    setDigits(str);
}

DigitString::DigitString(const DigitString& other) : digits(other.digits) {}

std::string DigitString::getDigits() const { return digits; }

void DigitString::setDigits(const std::string& str) throw(FormatException) {
    if (!isValidNumber(str)) {
        throw FormatException("DigitString Error: String contains invalid non-digit characters!");
    }
    digits = str;
}

long long DigitString::toValue() const { return std::stoll(digits); }

DigitString& DigitString::operator=(const DigitString& other) {
    if (this != &other) digits = other.digits;
    return *this;
}

DigitString::operator std::string() const { return digits; }

DigitString& DigitString::operator++() throw(FormatException) {
    long long val = toValue();
    setDigits(std::to_string(++val));
    return *this;
}

DigitString DigitString::operator++(int) throw(FormatException) {
    DigitString temp = *this;
    ++(*this);
    return temp;
}

DigitString& DigitString::operator--() throw(FormatException) {
    long long val = toValue();
    setDigits(std::to_string(--val));
    return *this;
}

DigitString DigitString::operator--(int) throw(FormatException) {
    DigitString temp = *this;
    --(*this);
    return temp;
}

DigitString operator+(const DigitString& a, const DigitString& b) {
    return DigitString(std::to_string(a.toValue() + b.toValue()));
}

DigitString operator-(const DigitString& a, const DigitString& b) {
    return DigitString(std::to_string(a.toValue() - b.toValue()));
}

DigitString operator*(const DigitString& a, const DigitString& b) {
    return DigitString(std::to_string(a.toValue() * b.toValue()));
}

DigitString operator/(const DigitString& a, const DigitString& b) throw(MathException*) {
    if (b.toValue() == 0) {
        throw new MathException("Math Error: Division by zero is strictly prohibited!");
    }
    return DigitString(std::to_string(a.toValue() / b.toValue()));
}

DigitString operator%(const DigitString& a, const DigitString& b) throw(MathException*) {
    if (b.toValue() == 0) throw new MathException("Math Error: Modulo by zero!");
    return DigitString(std::to_string(a.toValue() % b.toValue()));
}

bool operator==(const DigitString& a, const DigitString& b) { return a.toValue() == b.toValue(); }
bool operator<(const DigitString& a, const DigitString& b) { return a.toValue() < b.toValue(); }

std::istream& operator>>(std::istream& in, DigitString& obj) throw(FormatException, std::bad_exception) {
    std::string str;
    in >> str;
    if (str == "BAD") throw std::bad_exception();
    obj.setDigits(str);
    return in;
}

std::ostream& operator<<(std::ostream& out, const DigitString& obj) {
    out << obj.digits;
    return out;
}

// ==================== FRACTION ====================

Fraction::Fraction() : DigitString(), fractionalPart(0) {}

// Ініціалізація літерним рядком: шукаємо крапку і розділяємо
Fraction::Fraction(const std::string& str) throw(FormatException) {
    size_t dotPos = str.find('.');
    if (dotPos == std::string::npos) {
        setDigits(str);
        fractionalPart = 0;
    }
    else {
        setDigits(str.substr(0, dotPos)); // Ціла частина
        std::string fracStr = str.substr(dotPos + 1);

        // Очищення від зайвих нулів у кінці (наприклад, "700000" -> "7")
        fracStr.erase(fracStr.find_last_not_of('0') + 1, std::string::npos);
        if (fracStr.empty()) fracStr = "0";

        // Перевіряємо, чи дробова частина складається лише з цифр
        for (char c : fracStr) {
            if (!isdigit(c)) throw FormatException("Fraction Error: Invalid fractional part!");
        }

        long long fracVal = std::stoll(fracStr);

        // Якщо після видалення нулів дробова частина все ще надто велика 
        // (наприклад, при діленні вийшло 3.333333), просто обрізаємо її до 4 цифр (макс 9999)
        if (fracVal > 65535) {
            fracStr = fracStr.substr(0, 4);
            fracVal = std::stoll(fracStr);
        }

        fractionalPart = static_cast<unsigned short>(fracVal);
    }
}

Fraction::Fraction(const Fraction& other) : DigitString(other), fractionalPart(other.fractionalPart) {}

void Fraction::setFractional(unsigned short frac) { fractionalPart = frac; }
unsigned short Fraction::getFractional() const { return fractionalPart; }

// Спрощене перетворення в double для швидких операцій
double Fraction::toDouble() const {
    std::string full = digits + "." + std::to_string(fractionalPart);
    return std::stod(full);
}

Fraction& Fraction::operator=(const Fraction& other) {
    if (this != &other) {
        DigitString::operator=(other);
        fractionalPart = other.fractionalPart;
    }
    return *this;
}

Fraction::operator std::string() const {
    return digits + "." + std::to_string(fractionalPart);
}

// Арифметичні операції з використанням toDouble() для надійності
Fraction operator+(const Fraction& a, const Fraction& b) {
    double res = a.toDouble() + b.toDouble();
    return Fraction(std::to_string(res));
}

Fraction operator-(const Fraction& a, const Fraction& b) {
    double res = a.toDouble() - b.toDouble();
    return Fraction(std::to_string(res));
}

Fraction operator*(const Fraction& a, const Fraction& b) {
    double res = a.toDouble() * b.toDouble();
    return Fraction(std::to_string(res));
}

std::istream& operator>>(std::istream& in, Fraction& obj) throw(FormatException, std::bad_exception) {
    std::string str;
    in >> str;
    obj = Fraction(str); // Використовуємо наш конструктор з рядка
    return in;
}

std::ostream& operator<<(std::ostream& out, const Fraction& obj) {
    out << std::string(obj);
    return out;
}
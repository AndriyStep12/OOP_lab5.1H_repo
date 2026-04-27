#include <iostream>
#include "Fraction.h"

// Структури для демонстрації вирівнювання пам'яті (pragma pack)
struct UnpackedFraction {
    std::string digits;
    unsigned short frac;
};

#pragma pack(push, 1)
struct PackedFraction {
    std::string digits;
    unsigned short frac;
};
#pragma pack(pop)

using namespace std;

int main() {
    cout << "--- Lab Work 3.3 | Variant 25* ---" << endl;

    // 1. Ініціалізація літерним рядком
    cout << "\n[Test 1] Literal String Initialization:" << endl;
    try {
        Fraction f1("125.42");
        cout << "Parsed Fraction: " << f1 << endl;
        cout << "Integer Part (inherited): " << f1.getDigits() << endl;
        cout << "Fractional Part: " << f1.getFractional() << endl;
    }
    catch (const FormatException& e) { cerr << e.what() << endl; }

    // 2. Арифметика та генерація математичного винятку (за вказівником)
    cout << "\n[Test 2] Math operations & Division by Zero:" << endl;
    try {
        DigitString ds1("100");
        DigitString ds2("0");
        cout << "Attempting 100 / 0..." << endl;
        DigitString result = ds1 / ds2; // Викине MathException*
    }
    catch (MathException* e) {
        cerr << "Caught MathException by pointer: " << e->what() << endl;
        delete e; // ОБОВ'ЯЗКОВО видаляємо!
    }

    // 3. Виняток формату (передача за посиланням)
    cout << "\n[Test 3] Invalid format Exception:" << endl;
    try {
        Fraction badF("12a.45"); // Літера замість цифри
    }
    catch (const FormatException& e) {
        cerr << "Caught FormatException by reference: " << e.what() << endl;
    }

    // 4. Демонстрація відкритого та закритого успадкування
    cout << "\n[Test 4] Inheritance Types:" << endl;
    Fraction pub("5.1");
    // Ми можемо викликати метод батька напряму, бо успадкування public:
    cout << "Public inheritance allowed getDigits(): " << pub.getDigits() << endl;

    FractionPrivate priv("9.99");
    priv.displayPriv();
    // priv.getDigits() // ПОМИЛКА КОМПІЛЯЦІЇ! Метод закритий через private inheritance.

    // 5. Демонстрація #pragma pack(1)
    cout << "\n[Test 5] Memory Alignment (#pragma pack):" << endl;
    cout << "Size of Unpacked struct: " << sizeof(UnpackedFraction) << " bytes." << endl;
    cout << "Size of Packed struct: " << sizeof(PackedFraction) << " bytes." << endl;

    return 0;
}
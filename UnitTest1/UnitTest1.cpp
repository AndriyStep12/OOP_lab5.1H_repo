#include "pch.h"
#include "CppUnitTest.h"
#include "../Fraction.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab33Variant25Tests
{
    TEST_CLASS(FractionAndDigitStringTests)
    {
    public:
        TEST_METHOD(TestStringParsing)
        {
            Fraction f("2026.55");
            Assert::AreEqual(std::string("2026"), f.getDigits());
            Assert::AreEqual((unsigned short)55, f.getFractional());
        }

        TEST_METHOD(TestAddition)
        {
            Fraction f1("10.5");
            Fraction f2("2.2");
            Fraction res = f1 + f2;

            // 10.5 + 2.2 = 12.7
            Assert::AreEqual(std::string("12"), res.getDigits());
        }

        TEST_METHOD(TestFormatException)
        {
            auto func = [&] { Fraction f("hello.12"); };
            Assert::ExpectException<FormatException>(func);
        }

        // Тест 4: Виняток ділення на нуль в класі DigitString (за ВКАЗІВНИКОМ)
        TEST_METHOD(TestMathExceptionPointer)
        {
            DigitString a("50");
            DigitString b("0");

            // Лямбда намагається поділити на 0
            auto func = [&] { a / b; };
            Assert::ExpectException<MathException*>(func);
        }
    };
}
#include "pch.h"
#include "CppUnitTest.h"
#include "..\Net\extended_array.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest
{
    TEST_CLASS(ExtArrayTests)
    {
    public:
        TEST_METHOD(TestMean_ValidRange)
        {
            ExtArray<int> arr = { 1, 2, 3, 4, 5 };
            double result = arr.mean(1, 4);       
            Assert::AreEqual(3.0, result, 0.0001, L"Среднее значение должно быть 3.0");
        }

        // Тест для неверного диапазона 
        TEST_METHOD(TestMean_InvalidRange_StartGreaterOrEqualEnd)
        {
            ExtArray<int> arr = { 1, 2, 3, 4, 5 };
            try
            {
                double result = arr.mean(3, 2); 
                Assert::Fail(L"Должно быть выброшено исключение std::invalid_argument");
            }
            catch (const std::invalid_argument& e)
            {
                Assert::IsTrue(std::string(e.what()).find("Invalid range") != std::string::npos,
                    L"Исключение должно содержать сообщение 'Invalid range'");
            }
        }

        // Тест для массива bool
        TEST_METHOD(TestCheckSum_BoolArray)
        {
            ExtArray<bool> arr = { true, false, true, true };
            size_t result = arr.checkSum();
            Assert::AreEqual<size_t>(3, result, L"Количество true должно быть 3.");
        }

        // Тест для массива типа int
        TEST_METHOD(TestCheckSum_IntArray)
        {
            ExtArray<int> arr = { 1, 0, 1, 1 };
            size_t result = arr.checkSum();
            Assert::AreEqual<size_t>(3, result, L"Количество единиц должно быть 3.");
        }

        // Тест для масссива int с неверными значениями
        TEST_METHOD(TestCheckSum_IntArray_InvalidValues)
        {
            ExtArray<int> arr = { 1, 0, 2, 1 };
            Assert::ExpectException<std::logic_error>([&]() {
                arr.checkSum();
                }, L"Массив содержит значения, отличные от 0 и 1.");
        }

        // Тест для типа double
        TEST_METHOD(TestCheckSum_InvalidType)
        {
            ExtArray<double> arr = { 1.0, 0.0, 1.0 };
            Assert::ExpectException<std::bad_typeid>([&]() {
                arr.checkSum();
                }, L"Метод должен работать только с массивами типа bool или int.");
        }
    };
}
#include "pch.h"
#include "CppUnitTest.h"
#include "../lab10.3/Source.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace EmployeeProjectTests
{
    TEST_CLASS(EmployeeUnitTests)
    {
    public:

        // Тест 1: Перевірка пошуку за прізвищем
        TEST_METHOD(TestFindEmployeeBySurname)
        {
            // Arrange (Підготовка)
            int size = 2;
            Employee* arr = new Employee[size];
            arr[0] = { "Ivanov I.I.", "Manager", 2010, 5000.0 };
            arr[1] = { "Petrov P.P.", "Developer", 2020, 8000.0 };

            // Act (Дія)
            int index = findEmployeeBySurname(arr, size, "Petrov P.P");

            // Assert (Перевірка)
            Assert::AreEqual(1, index); // Має повернути індекс 1

            delete[] arr;
        }

        // Тест 2: Перевірка випадку, коли прізвища немає в списку
        TEST_METHOD(TestFindEmployeeNotFound)
        {
            int size = 1;
            Employee* arr = new Employee[size];
            arr[0] = { "Ivanov I.I.", "Manager", 2010, 5000.0 };

            int index = findEmployeeBySurname(arr, size, "Sidorov");

            Assert::AreEqual(-1, index); // Має повернути -1

            delete[] arr;
        }

        // Тест 3: Логіка розширення масиву (імітація addEmployee без cin)
        TEST_METHOD(TestArrayExpansionLogic)
        {
            int size = 1;
            Employee* arr = new Employee[size];
            arr[0] = { "First", "Dev", 2000, 1000.0 };

            // Імітуємо логіку функції addEmployee
            int newSize = size + 1;
            Employee* newArr = new Employee[newSize];
            for (int i = 0; i < size; i++) newArr[i] = arr[i];
            newArr[size] = { "Second", "Manager", 2021, 2000.0 };

            Assert::AreEqual(2, newSize);
            Assert::AreEqual(std::string("Second"), newArr[1].surnameInitials);

            delete[] arr;
            delete[] newArr;
        }
    };
}

           
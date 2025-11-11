#include "complex.h"
#include <iostream>
#include <stdexcept>
#include <windows.h>
int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    Complex num1 = { 10.0, 5.0 };  // A = 10 + 5i
    Complex num2 = { 0.0, 0.0 };   // B = 0 + 0i (ділення на нуль!)
    Complex num3 = { 2.0, 1.0 };   // C = 2 + 1i (нормальний дільник)
    std::cout << "=== Демонстрація обробки виключень для ділення комплексних чисел ===\n\n";
    // Демонстрація з нормальним дільником
    std::cout << "1. Тест з нормальним дільником (B=2+1i):\n";
    try {
        Complex result = divideComplexNoSpec(num1, num3);
        std::cout << "   Результат: " << result.real << " + " << result.imag << "i\n";
    }
    catch (const DivisionByZeroException& e) {
        std::cout << "   Перехоплено DivisionByZeroException\n";
    }
    catch (const std::exception& e) {
        std::cout << "   Перехоплено стандартне виключення: " << e.what() << "\n";
    }
    catch (...) {
        std::cout << "   Перехоплено невідоме виключення\n";
    }
    // Демонстрація з дільником = 0 для різних варіантів функції
    std::cout << "\n2. Тест з дільником = 0 (B=0+0i):\n";
    // Варіант 1 (Без специфікації)
    std::cout << "   Варіант 1 (Без специфікації): ";
    try {
        Complex result = divideComplexNoSpec(num1, num2);
        std::cout << "Результат: " << result.real << " + " << result.imag << "i\n";
    }
    catch (const DivisionByZeroException& e) 
    {
        std::cout << "Перехоплено DivisionByZeroException.\n";
    }
    catch (...) {
        std::cout << "Перехоплено інше виключення.\n";
    }
    // Варіант 2 (NoExcept)
    std::cout << "   Варіант 2 (NoExcept/Spec throw()): ";
    // У реальному коді тут був би виклик, але ми його закоментовали, щоб програма не завершилася
    // Complex result2 = divideComplexThrowNoExcept(num1, num2);
    std::cout << "Функція не викликана (щоб уникнути завершення програми).\n";
    std::cout << "   (У реальності: при діленні на 0 ця функція викличе std::terminate())\n";
    // Варіант 3 (Стандартне виключення)
    std::cout << "   Варіант 3 (Стандартне виключення): ";
    try {
        Complex result = divideComplexStdException(num1, num2);
        std::cout << "Результат: " << result.real << " + " << result.imag << "i\n";
    }
    catch (const std::runtime_error& e) 
    {
        std::cout << "Перехоплено std::runtime_error: " << e.what() << "\n";
    }
    catch (...) {
        std::cout << "Перехоплено інше виключення.\n";
    }
    // Варіант 4 (Власне виключення з параметрами)
    std::cout << "   Варіант 4 (Власне виключення): ";
    try {
        Complex result = divideComplexCustomException(num1, num2);
        std::cout << "Результат: " << result.real << " + " << result.imag << "i\n";
    }
    catch (const DivisionByZeroWithParamsException& e) 
    {
        std::cout << "Перехоплено DivisionByZeroWithParamsException.\n";
        std::cout << "   Параметри: A(" << e.a_real << ", " << e.a_imag << "), B(" << e.b_real << ", " << e.b_imag << ")\n";
    }
    catch (...) {
        std::cout << "Перехоплено інше виключення.\n";
    }
    // Демонстрація виключення-спадкоємця
    std::cout << "\n3. Тест з виключенням-спадкоємцем (B=0+0i):\n";
    try {
        // Симулюємо ділення всередині блоку try з киданням похідного виключення
        double denominator = num2.real * num2.real + num2.imag * num2.imag;
        if (denominator == 0) {
            throw DivisionByZeroDerivedException(num1.real, num1.imag, num2.real, num2.imag);
        }
        Complex result;
        result.real = (num1.real * num2.real + num1.imag * num2.imag) / denominator;
        result.imag = (num1.imag * num2.real - num1.real * num2.imag) / denominator;
        std::cout << "Результат: " << result.real << " + " << result.imag << "i\n";
    }
    catch (const DivisionByZeroDerivedException& e) 
    {
        std::cout << "Перехоплено DivisionByZeroDerivedException: " << e.what() << "\n";
        std::cout << "   Дані з об'єкта: A(" << e.a_real << ", " << e.a_imag << "), B(" << e.b_real << ", " << e.b_imag << ")\n";
    }
    catch (const std::exception& e) 
    {
        std::cout << "Перехоплено виключення (базовий клас): " << e.what() << "\n";
    }
    catch (...) 
    {
        std::cout << "Перехоплено невідоме виключення.\n";
    }
    // Додатковий тест: успішне ділення для варіанту 4
    std::cout << "\n4. Додатковий тест: успішне ділення для варіанту 4:\n";
    try 
    {
        Complex result = divideComplexCustomException(num1, num3);
        std::cout << "   Результат ділення (" << num1.real << "+" << num1.imag << "i)/("
            << num3.real << "+" << num3.imag << "i) = "
            << result.real << " + " << result.imag << "i\n";
    }
    catch (const DivisionByZeroWithParamsException& e) 
    {
        std::cout << "   Перехоплено DivisionByZeroWithParamsException.\n";
    }
    catch (...) 
    {
        std::cout << "   Перехоплено інше виключення.\n";
    }
    // Тест з користувацьким вводом
    std::cout << "\n5. Демонстрація з користувацьким вводом:\n";
    try
    {
        Complex userA, userB;
        std::cout << "   Введіть комплексне число A (дійсна уявна): ";
        std::cin >> userA.real >> userA.imag;
        std::cout << "   Введіть комплексне число B (дійсна уявна): ";
        std::cin >> userB.real >> userB.imag;
        Complex result = divideComplexNoSpec(userA, userB);
        std::cout << "   Результат: " << result.real << " + " << result.imag << "i\n";
    }
    catch (const DivisionByZeroException& e) 
    {
        std::cout << "   Помилка: Спроба ділення на нуль!\n";
    }
    catch (const std::exception& e) 
    {
        std::cout << "   Помилка: " << e.what() << "\n";
    }
    std::cout << "\n=== Демонстрація завершена ===\n";
    // Чекаємо натискання клавіші перед завершенням
    std::cout << "\nНатисніть Enter для виходу...";
    std::cin.ignore();
    std::cin.get();
    return 0;
}
#ifndef COMPLEX_H
#define COMPLEX_H
#include <stdexcept>
#include <string>
// Структура для комплексного числа
struct Complex {
    double real;
    double imag;
};
// 1. Власне виключення як порожній клас
class DivisionByZeroException {};
// 2. Власне виключення як незалежний клас із полями-параметрами функції
class DivisionByZeroWithParamsException 
{
public:
    double a_real, a_imag, b_real, b_imag;
    DivisionByZeroWithParamsException(double a_r, double a_i, double b_r, double b_i)
        : a_real(a_r), a_imag(a_i), b_real(b_r), b_imag(b_i) {
    }
};
// 3. Власне виключення як спадкоємець від стандартного виключення з полями
class DivisionByZeroDerivedException : public std::runtime_error 
{
public:
    double a_real, a_imag, b_real, b_imag;
    DivisionByZeroDerivedException(double a_r, double a_i, double b_r, double b_i)
        : std::runtime_error("Division by zero complex number attempted with A=(" +
            std::to_string(a_r) + ", " + std::to_string(a_i) +
            "), B=(" + std::to_string(b_r) + ", " + std::to_string(b_i) + ")"),
        a_real(a_r), a_imag(a_i), b_real(b_r), b_imag(b_i) 
    {
    }
};
// Прототипи функцій для ділення комплексних чисел
// ВАРІАНТ 1: Без специфікації виключень
Complex divideComplexNoSpec(const Complex& a, const Complex& b);
// ВАРІАНТ 2: Зі специфікацією throw() (не генерує виключень)
Complex divideComplexThrowNoExcept(const Complex& a, const Complex& b) noexcept;
// ВАРІАНТ 3: З конкретною специфікацією з відповідним стандартним виключенням
Complex divideComplexStdException(const Complex& a, const Complex& b);
// ВАРІАНТ 4: Специфікація із власним реалізованим виключенням
Complex divideComplexCustomException(const Complex& a, const Complex& b);
#endif 
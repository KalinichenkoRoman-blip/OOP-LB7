#include "complex.h"
#include <iostream>
// ВАРІАНТ 1: Без специфікації виключень
Complex divideComplexNoSpec(const Complex& a, const Complex& b) 
{
    double denominator = b.real * b.real + b.imag * b.imag;
    if (denominator == 0) {
        throw DivisionByZeroException();
    }
    Complex result;
    result.real = (a.real * b.real + a.imag * b.imag) / denominator;
    result.imag = (a.imag * b.real - a.real * b.imag) / denominator;
    return result;
}
// ВАРІАНТ 2: Зі специфікацією throw() (не генерує виключень)
Complex divideComplexThrowNoExcept(const Complex& a, const Complex& b) noexcept
{
    double denominator = b.real * b.real + b.imag * b.imag;
    if (denominator == 0) {
        std::cerr << "Помилка: Ділення на нуль у функції noexcept. Завершення програми.\n";
        std::terminate();
    }
    Complex result;
    result.real = (a.real * b.real + a.imag * b.imag) / denominator;
    result.imag = (a.imag * b.real - a.real * b.imag) / denominator;
    return result;
}
// ВАРІАНТ 3: З конкретною специфікацією з відповідним стандартним виключенням
Complex divideComplexStdException(const Complex& a, const Complex& b) 
{
    double denominator = b.real * b.real + b.imag * b.imag;
    if (denominator == 0) {
        throw std::runtime_error("Виникло ділення на комплексний нуль.");
    }
    Complex result;
    result.real = (a.real * b.real + a.imag * b.imag) / denominator;
    result.imag = (a.imag * b.real - a.real * b.imag) / denominator;
    return result;
}
// ВАРІАНТ 4: Специфікація із власним реалізованим виключенням
Complex divideComplexCustomException(const Complex& a, const Complex& b) 
{
    double denominator = b.real * b.real + b.imag * b.imag;
    if (denominator == 0) {
        throw DivisionByZeroWithParamsException(a.real, a.imag, b.real, b.imag);
    }
    Complex result;
    result.real = (a.real * b.real + a.imag * b.imag) / denominator;
    result.imag = (a.imag * b.real - a.real * b.imag) / denominator;
    return result;
}

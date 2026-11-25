#ifndef UTILS_HPP
#define UTILS_HPP
#include <iostream>
#include <limits>

template<typename T>
T vvod_chisla(T min_znach, T max_znach) {
    T znachenie;
    while (!(std::cin >> znachenie) || std::cin.peek() != '\n' || znachenie < min_znach || znachenie > max_znach) {
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
        std::cout << "Ошибка. Введите корректное значение: ";
    }
    return znachenie;
}
#endif

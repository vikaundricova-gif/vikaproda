#ifndef UTILS_HPP
#define UTILS_HPP
#include <iostream>
#include <limits>
#include <unordered_map>
#include <unordered_set>
#include <string>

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
template<typename Obj, typename Param>
using Filtr = bool(const Obj&, const Param&);
template<typename Obj, typename Param>
std::unordered_set<int> nayti_po_filtru(const std::unordered_map<int, Obj>& obyekty, Filtr<Obj, Param> proverka, const Param& param) {
    std::unordered_set<int> rezultat;
    for (const auto& [id, obyekt] : obyekty)
        if (proverka(obyekt, param)) rezultat.insert(id);
    return rezultat;
}
#endif

#include "stantsiya.hpp"
#include "zhurnal.hpp"
#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

bool eto_tseloe_chislo_s(const string& str) {
    if (str.empty()) return false;
    for (size_t i = 0; i < str.length(); i++) {
        if (str[i] < 48 || str[i] > 57) {
            return false;
        }
    }
    return true;
}

template <typename T>
T vvod_chiska_s(const string& priglashenie) {
    string vvod;
    while (true) {
        cout << priglashenie;
        cin >> vvod;

        if (!eto_tseloe_chislo_s(vvod)) {
            cout << "Ошибка: введено не целое число! Пожалуйста, повторите ввод.\n";
            continue;
        }

        if constexpr (is_same_v<T, int>) {
            return stoi(vvod);
        }
        else {
            return stod(vvod);
        }
    }
}

void dobavit_stantsiyu(vector<Stantsiya>& spisok_stantsiy, int& sleduyushchiy_id) {
    Stantsiya s;
    s.unikalny_id = sleduyushchiy_id++;

    cout << "Введите название станции: ";
    cin >> ws;
    getline(cin, s.naimenovanie);

    s.vsego_tsekhov = vvod_chiska_s<int>("Введите общее количество цехов (> 0): ");
    while (s.vsego_tsekhov <= 0) {
        cout << "Количество цехов должно быть больше нуля!\n";
        s.vsego_tsekhov = vvod_chiska_s<int>("Введите общее количество цехов (> 0): ");
    }

    s.rabotayushchikh_tsekhov = vvod_chiska_s<int>("Введите количество работающих цехов: ");
    while (s.rabotayushchikh_tsekhov < 0 || s.rabotayushchikh_tsekhov > s.vsego_tsekhov) {
        cout << "Ошибка! Число работающих цехов от 0 до " << s.vsego_tsekhov << "!\n";
        s.rabotayushchikh_tsekhov = vvod_chiska_s<int>("Введите количество работающих цехов: ");
    }

    s.koeff_effektivnosti = vvod_chiska_s<double>("Введите коэффициент эффективности (>= 0): ");
    while (s.koeff_effektivnosti < 0) {
        cout << "Коэффициент не может быть отрицательным!\n";
        s.koeff_effektivnosti = vvod_chiska_s<double>("Введите коэффициент эффективности: ");
    }

    spisok_stantsiy.push_back(s);
    zapisat_v_zhurnal("Добавлена станция ID: " + to_string(s.unikalny_id));
    cout << "Станция успешно добавлена с ID: " << s.unikalny_id << "\n\n";
}

void poisk_stantsiy(const vector<Stantsiya>& spisok_stantsiy) {
    if (spisok_stantsiy.empty()) {
        cout << "Список станций пуст.\n";
        return;
    }
    int vybor = vvod_chiska_s<int>("Фильтр станций:\n1. По названию\n2. По проценту незадействованных цехов\nВыберите вариант: ");

    if (vybor == 1) {
        string zapros;
        cout << "Введите строку для поиска: ";
        cin >> ws;
        getline(cin, zapros);
        cout << "Результаты поиска:\n";
        bool naydeno = false;
        for (const auto& s : spisok_stantsiy) {
            if (s.naimenovanie.find(zapros) != string::npos) {
                double nezadeystvovano_protsent = 0.0;
                if (s.vsego_tsekhov > 0) {
                    nezadeystvovano_protsent = (double)(s.vsego_tsekhov - s.rabotayushchikh_tsekhov) / s.vsego_tsekhov * 100.0;
                }
                cout << "ID: " << s.unikalny_id << " | Название: " << s.naimenovanie
                    << " | Всего цехов: " << s.vsego_tsekhov << " | Работающих: " << s.rabotayushchikh_tsekhov
                    << " | Незадействовано: " << nezadeystvovano_protsent << "%\n";
                naydeno = true;
            }
        }
        if (!naydeno) cout << "Ничего не найдено.\n";
        zapisat_v_zhurnal("Поиск станций по названию");
    }
    else if (vybor == 2) {
        double tselevoy_protsent = vvod_chiska_s<double>("Введите минимальный процент незадействованных цехов (0 - 100): ");
        cout << "Результаты поиска:\n";
        bool naydeno = false;
        for (const auto& s : spisok_stantsiy) {
            double nezadeystvovano_protsent = 0.0;
            if (s.vsego_tsekhov > 0) {
                nezadeystvovano_protsent = (double)(s.vsego_tsekhov - s.rabotayushchikh_tsekhov) / s.vsego_tsekhov * 100.0;
            }
            if (nezadeystvovano_protsent >= tselevoy_protsent) {
                cout << "ID: " << s.unikalny_id << " | Название: " << s.naimenovanie
                    << " | Всего цехов: " << s.vsego_tsekhov << " | Работающих: " << s.rabotayushchikh_tsekhov
                    << " | Незадействовано: " << nezadeystvovano_protsent << "%\n";
                naydeno = true;
            }
        }
        if (!naydeno) cout << "Ничего не найдено.\n";
        zapisat_v_zhurnal("Поиск станций по проценту незадействованных цехов");
    }
    else {
        cout << "Неверный выбор.\n";
    }
}
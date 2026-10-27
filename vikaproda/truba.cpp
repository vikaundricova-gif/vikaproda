#include "truba.hpp"
#include "zhurnal.hpp"
#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

// Проверка строки на то, что в ней ТОЛЬКО целое положительное число (цифры ASCII 48..57)
bool eto_tseloe_chislo_t(const string& str) {
    if (str.empty()) return false;
    for (size_t i = 0; i < str.length(); i++) {
        if (str[i] < 48 || str[i] > 57) {
            return false; // Отметает буквы, точки, запятые, минусы и символы
        }
    }
    return true;
}

template <typename T>
T vvod_chiska_t(const string& priglashenie) {
    string vvod;
    while (true) {
        cout << priglashenie;
        cin >> vvod;

        if (!eto_tseloe_chislo_t(vvod)) {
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

void dobavit_trubu(vector<Truba>& spisok_trub, int& sleduyushchiy_id) {
    Truba t;
    t.unikalny_id = sleduyushchiy_id++;

    cout << "Введите название трубы: ";
    cin >> ws;
    getline(cin, t.naimenovanie);

    t.dlina = vvod_chiska_t<double>("Введите длину трубы (> 0): ");
    while (t.dlina <= 0) {
        cout << "Длина должна быть больше нуля!\n";
        t.dlina = vvod_chiska_t<double>("Введите длину трубы (> 0): ");
    }

    t.diametr = vvod_chiska_t<double>("Введите диаметр трубы (> 0): ");
    while (t.diametr <= 0) {
        cout << "Диаметр должен быть больше нуля!\n";
        t.diametr = vvod_chiska_t<double>("Введите диаметр трубы (> 0): ");
    }

    int status_remonta = vvod_chiska_t<int>("Находится ли труба в ремонте? (1 - да, 0 - нет): ");
    while (status_remonta != 0 && status_remonta != 1) {
        cout << "Введите 1 (да) или 0 (нет): ";
        status_remonta = vvod_chiska_t<int>("");
    }
    t.v_remonte = (status_remonta == 1);

    spisok_trub.push_back(t);
    zapisat_v_zhurnal("Добавлена труба ID: " + to_string(t.unikalny_id));
    cout << "Труба успешно добавлена с ID: " << t.unikalny_id << "\n\n";
}

void poisk_trub(const vector<Truba>& spisok_trub) {
    if (spisok_trub.empty()) {
        cout << "Список труб пуст.\n";
        return;
    }
    int vybor = vvod_chiska_t<int>("Фильтр труб:\n1. По названию\n2. По признаку 'в ремонте'\nВыберите вариант: ");

    if (vybor == 1) {
        string zapros;
        cout << "Введите строку для поиска: ";
        cin >> ws;
        getline(cin, zapros);
        cout << "Результаты поиска:\n";
        bool naydeno = false;
        for (const auto& t : spisok_trub) {
            if (t.naimenovanie.find(zapros) != string::npos) {
                cout << "ID: " << t.unikalny_id << " | Название: " << t.naimenovanie
                    << " | Длина: " << t.dlina << " | Диаметр: " << t.diametr
                    << " | В ремонте: " << (t.v_remonte ? "Да" : "Нет") << "\n";
                naydeno = true;
            }
        }
        if (!naydeno) cout << "Ничего не найдено.\n";
        zapisat_v_zhurnal("Поиск труб по названию");
    }
    else if (vybor == 2) {
        int status = vvod_chiska_t<int>("Искать трубы в ремонте? (1 - да, 0 - нет): ");
        bool status_bool = (status != 0);
        cout << "Результаты поиска:\n";
        bool naydeno = false;
        for (const auto& t : spisok_trub) {
            if (t.v_remonte == status_bool) {
                cout << "ID: " << t.unikalny_id << " | Название: " << t.naimenovanie
                    << " | Длина: " << t.dlina << " | Диаметр: " << t.diametr
                    << " | В ремонте: " << (t.v_remonte ? "Да" : "Нет") << "\n";
                naydeno = true;
            }
        }
        if (!naydeno) cout << "Ничего не найдено.\n";
        zapisat_v_zhurnal("Поиск труб по статусу ремонта");
    }
    else {
        cout << "Неверный выбор.\n";
    }
}

void paketnoe_redaktirovanie_trub(vector<Truba>& spisok_trub) {
    if (spisok_trub.empty()) {
        cout << "Нет труб для пакетной обработки.\n";
        return;
    }

    int filtr_vybor = vvod_chiska_t<int>("Выберите критерий для выборки труб:\n1. Все трубы\n2. Только трубы в ремонте\n3. Только исправные трубы\nВаш выбор: ");

    vector<int> vybrannye_id;
    for (const auto& t : spisok_trub) {
        if (filtr_vybor == 1) {
            vybrannye_id.push_back(t.unikalny_id);
        }
        else if (filtr_vybor == 2 && t.v_remonte) {
            vybrannye_id.push_back(t.unikalny_id);
        }
        else if (filtr_vybor == 3 && !t.v_remonte) {
            vybrannye_id.push_back(t.unikalny_id);
        }
    }

    if (vybrannye_id.empty()) {
        cout << "По вашему запросу трубы не найдены.\n";
        return;
    }

    cout << "Найдено труб: " << vybrannye_id.size() << "\n";
    int deystvie_vybor = vvod_chiska_t<int>("Что сделать с найденными трубами?\n1. Изменить статус ремонта\n2. Удалить все найденные\n3. Выбрать конкретные ID\nВаш выбор: ");

    if (deystvie_vybor == 1) {
        int novyy_status_val = vvod_chiska_t<int>("Установите новый статус ремонта (1 - в ремонте, 0 - работает): ");
        bool novyy_status = (novyy_status_val != 0);
        for (auto& t : spisok_trub) {
            if (find(vybrannye_id.begin(), vybrannye_id.end(), t.unikalny_id) != vybrannye_id.end()) {
                t.v_remonte = novyy_status;
            }
        }
        zapisat_v_zhurnal("Пакетное изменение статуса труб");
        cout << "Статус успешно изменен!\n";
    }
    else if (deystvie_vybor == 2) {
        spisok_trub.erase(remove_if(spisok_trub.begin(), spisok_trub.end(), [&](const Truba& t) {
            return find(vybrannye_id.begin(), vybrannye_id.end(), t.unikalny_id) != vybrannye_id.end();
            }), spisok_trub.end());
        zapisat_v_zhurnal("Пакетное удаление труб");
        cout << "Найденные трубы удалены!\n";
    }
    else if (deystvie_vybor == 3) {
        cout << "Введите ID выбранной трубы: ";
        int polzovatelskiy_id = vvod_chiska_t<int>("");

        if (find(vybrannye_id.begin(), vybrannye_id.end(), polzovatelskiy_id) == vybrannye_id.end()) {
            cout << "Введенный ID не входит в список найденных.\n";
            return;
        }

        int pod_deystvie = vvod_chiska_t<int>("Действие: 1 - Изменить статус, 2 - Удалить: ");
        if (pod_deystvie == 1) {
            int novyy_status_val = vvod_chiska_t<int>("Новый статус (1/0): ");
            bool novyy_status = (novyy_status_val != 0);
            for (auto& t : spisok_trub) {
                if (t.unikalny_id == polzovatelskiy_id) {
                    t.v_remonte = novyy_status;
                }
            }
            zapisat_v_zhurnal("Изменение статуса конкретной трубы");
        }
        else if (pod_deystvie == 2) {
            spisok_trub.erase(remove_if(spisok_trub.begin(), spisok_trub.end(), [&](const Truba& t) {
                return t.unikalny_id == polzovatelskiy_id;
                }), spisok_trub.end());
            zapisat_v_zhurnal("Удаление конкретной трубы");
        }
        cout << "Операция завершена!\n";
    }
    else {
        cout << "Неверный выбор действия.\n";
    }
}
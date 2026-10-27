#define NOMINMAX
#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
#include <limits>
#include <windows.h>

#include "truba.hpp"
#include "stantsiya.hpp"
#include "zhurnal.hpp"

using namespace std;

void vyvesti_vse(const vector<Truba>& spisok_trub, const vector<Stantsiya>& spisok_stantsiy) {
    cout << "\nСПИСОК ТРУБ:\n";
    if (spisok_trub.empty()) {
        cout << "Нет труб.\n";
    }
    else {
        for (const auto& t : spisok_trub) {
            cout << "ID: " << t.unikalny_id << " | Название: " << t.naimenovanie
                << " | Длина: " << t.dlina << " | Диаметр: " << t.diametr
                << " | В ремонте: " << (t.v_remonte ? "Да" : "Нет") << "\n";
        }
    }

    cout << "\nСПИСОК СТАНЦИЙ:\n";
    if (spisok_stantsiy.empty()) {
        cout << "Нет станций.\n";
    }
    else {
        for (const auto& s : spisok_stantsiy) {
            double nezadeystvovano_protsent = 0.0;
            if (s.vsego_tsekhov > 0) {
                nezadeystvovano_protsent = (double)(s.vsego_tsekhov - s.rabotayushchikh_tsekhov) / s.vsego_tsekhov * 100.0;
            }
            cout << "ID: " << s.unikalny_id << " | Название: " << s.naimenovanie
                << " | Всего цехов: " << s.vsego_tsekhov
                << " | Работающих: " << s.rabotayushchikh_tsekhov
                << " | Незадействовано (%): " << nezadeystvovano_protsent
                << " | Эффективность: " << s.koeff_effektivnosti << "\n";
        }
    }
    cout << endl;
    zapisat_v_zhurnal("Просмотр всех объектов");
}

void udalit_obekt(vector<Truba>& spisok_trub, vector<Stantsiya>& spisok_stantsiy) {
    int tip;
    cout << "Что удалить?\n1. Трубу по ID\n2. Станцию по ID\nВыберите: ";
    cin >> tip;
    if (cin.fail()) {
        cin.clear();
        cin.ignore((numeric_limits<streamsize>::max)(), '\n');
        cout << "Неверный ввод!\n";
        return;
    }

    if (tip == 1) {
        if (spisok_trub.empty()) {
            cout << "Список труб пуст.\n";
            return;
        }
        int id;
        cout << "Введите ID трубы для удаления: ";
        cin >> id;
        auto it = remove_if(spisok_trub.begin(), spisok_trub.end(), [id](const Truba& t) { return t.unikalny_id == id; });
        if (it != spisok_trub.end()) {
            spisok_trub.erase(it, spisok_trub.end());
            zapisat_v_zhurnal("Удалена труба ID: " + to_string(id));
            cout << "Труба успешно удалена.\n";
        }
        else {
            cout << "Труба с таким ID не найдена.\n";
        }
    }
    else if (tip == 2) {
        if (spisok_stantsiy.empty()) {
            cout << "Список станций пуст.\n";
            return;
        }
        int id;
        cout << "Введите ID станции для удаления: ";
        cin >> id;
        auto it = remove_if(spisok_stantsiy.begin(), spisok_stantsiy.end(), [id](const Stantsiya& s) { return s.unikalny_id == id; });
        if (it != spisok_stantsiy.end()) {
            spisok_stantsiy.erase(it, spisok_stantsiy.end());
            zapisat_v_zhurnal("Удалена станция ID: " + to_string(id));
            cout << "Станция успешно удалена.\n";
        }
        else {
            cout << "Станция с таким ID не найдена.\n";
        }
    }
    else {
        cout << "Неверный выбор.\n";
    }
}

void sohranit_dannyye(const vector<Truba>& spisok_trub, const vector<Stantsiya>& spisok_stantsiy) {
    string imya_fayla;
    cout << "Введите имя файла для сохранения: ";
    cin >> ws;
    getline(cin, imya_fayla);

    ofstream fout(imya_fayla);
    if (!fout.is_open()) {
        cout << "Ошибка открытия файла для записи!\n";
        return;
    }

    fout << spisok_trub.size() << "\n";
    for (const auto& t : spisok_trub) {
        fout << t.unikalny_id << "\n" << t.naimenovanie << "\n" << t.dlina << " " << t.diametr << " " << t.v_remonte << "\n";
    }

    fout << spisok_stantsiy.size() << "\n";
    for (const auto& s : spisok_stantsiy) {
        fout << s.unikalny_id << "\n" << s.naimenovanie << "\n" << s.vsego_tsekhov << " " << s.rabotayushchikh_tsekhov << " " << s.koeff_effektivnosti << "\n";
    }

    fout.close();
    zapisat_v_zhurnal("Сохранение в файл: " + imya_fayla);
    cout << "Данные успешно сохранены в файл: " << imya_fayla << "\n\n";
}

void zagruzit_dannyye(vector<Truba>& spisok_trub, vector<Stantsiya>& spisok_stantsiy, int& sleduyushchiy_id_truby, int& sleduyushchiy_id_stantsii) {
    string imya_fayla;
    cout << "Введите имя файла для загрузки: ";
    cin >> ws;
    getline(cin, imya_fayla);

    ifstream fin(imya_fayla);
    if (!fin.is_open()) {
        cout << "Ошибка открытия файла для чтения!\n";
        return;
    }

    vector<Truba> temp_trub;
    vector<Stantsiya> temp_stantsiy;
    int max_pipe_id = 0;
    int max_station_id = 0;

    size_t kolichestvo_trub;
    if (!(fin >> kolichestvo_trub)) {
        cout << "Ошибка чтения файла.\n";
        return;
    }
    for (size_t i = 0; i < kolichestvo_trub; ++i) {
        Truba t;
        if (!(fin >> t.unikalny_id)) break;
        fin.ignore();
        getline(fin, t.naimenovanie);
        if (!(fin >> t.dlina >> t.diametr >> t.v_remonte)) break;
        temp_trub.push_back(t);
        if (t.unikalny_id > max_pipe_id) max_pipe_id = t.unikalny_id;
    }

    size_t kolichestvo_stantsiy;
    if (!(fin >> kolichestvo_stantsiy)) {
        cout << "Ошибка чтения файла.\n";
        return;
    }
    for (size_t i = 0; i < kolichestvo_stantsiy; ++i) {
        Stantsiya s;
        if (!(fin >> s.unikalny_id)) break;
        fin.ignore();
        getline(fin, s.naimenovanie);
        if (!(fin >> s.vsego_tsekhov >> s.rabotayushchikh_tsekhov >> s.koeff_effektivnosti)) break;
        temp_stantsiy.push_back(s);
        if (s.unikalny_id > max_station_id) max_station_id = s.unikalny_id;
    }

    fin.close();

    spisok_trub = temp_trub;
    spisok_stantsiy = temp_stantsiy;
    sleduyushchiy_id_truby = max_pipe_id + 1;
    sleduyushchiy_id_stantsii = max_station_id + 1;

    zapisat_v_zhurnal("Загрузка из файла: " + imya_fayla);
    cout << "Данные успешно загружены из файла: " << imya_fayla << "\n\n";
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    vector<Truba> spisok_trub;
    vector<Stantsiya> spisok_stantsiy;
    int sleduyushchiy_id_truby = 1;
    int sleduyushchiy_id_stantsii = 1;

    int vybor;
    do {
        cout << "МЕНЮ:\n"
            << "1. Добавить трубу\n"
            << "2. Добавить станцию\n"
            << "3. Просмотреть все объекты\n"
            << "4. Поиск труб\n"
            << "5. Поиск станций\n"
            << "6. Пакетное редактирование труб\n"
            << "7. Удалить объект\n"
            << "8. Сохранить в файл\n"
            << "9. Загрузить из файла\n"
            << "0. Выход\n"
            << "Выберите пункт: ";
        cin >> vybor;

        if (cin.fail()) {
            cin.clear();
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');
            cout << "Неверный ввод! Введите номер пункта.\n\n";
            continue;
        }

        switch (vybor) {
        case 1: dobavit_trubu(spisok_trub, sleduyushchiy_id_truby); break;
        case 2: dobavit_stantsiyu(spisok_stantsiy, sleduyushchiy_id_stantsii); break;
        case 3: vyvesti_vse(spisok_trub, spisok_stantsiy); break;
        case 4: poisk_trub(spisok_trub); break;
        case 5: poisk_stantsiy(spisok_stantsiy); break;
        case 6: paketnoe_redaktirovanie_trub(spisok_trub); break;
        case 7: udalit_obekt(spisok_trub, spisok_stantsiy); break;
        case 8: sohranit_dannyye(spisok_trub, spisok_stantsiy); break;
        case 9: zagruzit_dannyye(spisok_trub, spisok_stantsiy, sleduyushchiy_id_truby, sleduyushchiy_id_stantsii); break;
        case 0: cout << "Выход.\n"; break;
        default: cout << "Неверный пункт меню. Попробуйте снова.\n\n";
        }
    } while (vybor != 0);

    return 0;
}
#include "truba.hpp"
#include "utils.hpp"
#include "zhurnal.hpp"
#include <algorithm>
#include <unordered_set>
using namespace std;

int Truba::sleduyushchiy_id = 1;
unordered_map<int, Truba> Truba::spisok_trub;
Truba::Truba() : unikalny_id(sleduyushchiy_id++), dlina(0), diametr(0), v_remonte(false) {}
int Truba::getId() const { return unikalny_id; }
void Truba::editRepair(bool value) { v_remonte = value; }
void Truba::edit() {
    cout << "Изменение статуса трубы: 1 - в ремонте, 0 - работает: ";
    editRepair(vvod_chisla<int>(0, 1) == 1);
}
void Truba::dobavit() {
    Truba t; cin >> t; spisok_trub.emplace(t.getId(), t);
    zapisat_v_zhurnal("Добавлена труба ID: " + to_string(t.getId()));
}
void Truba::vyvesti_vse() {
    if (spisok_trub.empty()) { cout << "Труб пока нет.\n"; return; }
    for (const auto& [id, t] : spisok_trub) cout << t << '\n';
}
void Truba::redaktirovat() {
    cout << "Введите ID трубы: "; int id = vvod_chisla<int>(1, 1000000000);
    auto it = spisok_trub.find(id);
    if (it == spisok_trub.end()) cout << "Труба не найдена.\n";
    else { it->second.edit(); cout << it->second << '\n'; zapisat_v_zhurnal("Изменена труба ID: " + to_string(id)); }
}
void Truba::udalit() {
    cout << "Введите ID трубы: "; int id = vvod_chisla<int>(1, 1000000000);
    if (spisok_trub.erase(id)) { cout << "Труба удалена.\n"; zapisat_v_zhurnal("Удалена труба ID: " + to_string(id)); }
    else cout << "Труба не найдена.\n";
}
void Truba::poisk() {
    cout << "1 - по названию, 2 - по статусу ремонта: ";
    int vybor = vvod_chisla<int>(1, 2); bool naydeno = false;
    if (vybor == 1) {
        string zapros; cout << "Введите название или часть: "; getline(cin >> ws, zapros);
        for (const auto& [id,t] : spisok_trub)
            if (t.naimenovanie.find(zapros) != string::npos) { cout << t << '\n'; naydeno = true; }
    } else {
        cout << "1 - в ремонте, 0 - работает: "; bool status = vvod_chisla<int>(0,1) == 1;
        for (const auto& [id,t] : spisok_trub)
            if (t.v_remonte == status) { cout << t << '\n'; naydeno = true; }
    }
    if (!naydeno) cout << "Ничего не найдено.\n";
}
void Truba::paketnoe_redaktirovanie() {
    cout << "Выберите статус для поиска: 1 - в ремонте, 0 - работает: ";
    bool status = vvod_chisla<int>(0,1) == 1;
    unordered_set<int> ids;
    for (const auto& [id,t] : spisok_trub) if (t.v_remonte == status) { ids.insert(id); cout << t << '\n'; }
    if (ids.empty()) { cout << "Трубы не найдены.\n"; return; }
    cout << "1 - убрать из ремонта, 2 - отправить в ремонт, 3 - удалить: ";
    int deystvie = vvod_chisla<int>(1,3);
    for (int id : ids) {
        if (deystvie == 3) spisok_trub.erase(id);
        else spisok_trub.at(id).editRepair(deystvie == 2);
    }
    zapisat_v_zhurnal("Пакетное редактирование труб");
    cout << "Готово.\n";
}
void Truba::sohranit_dannyye() {
    string imya; cout << "Файл для труб: "; getline(cin >> ws, imya);
    ofstream fout(imya);
    if (!fout) { cout << "Не удалось открыть файл.\n"; return; }
    fout << spisok_trub.size() << '\n';
    for (const auto& [id,t] : spisok_trub) fout << t;
    cout << "Трубы сохранены.\n";
}
void Truba::zagruzit_dannyye() {
    string imya; cout << "Файл с трубами: "; getline(cin >> ws, imya);
    ifstream fin(imya); if (!fin) { cout << "Не удалось открыть файл.\n"; return; }
    int n; if (!(fin >> n) || n < 0) { cout << "Неверный файл.\n"; return; }
    unordered_map<int,Truba> novye;
    for (int i=0; i<n; ++i) { Truba t; if (!(fin >> t)) { cout << "Ошибка чтения.\n"; return; } novye.emplace(t.getId(),t); }
    spisok_trub.swap(novye); cout << "Трубы загружены.\n";
}
ostream& operator<<(ostream& out, const Truba& t) {
    return out << "ID: " << t.unikalny_id << " | Название: " << t.naimenovanie
        << " | Длина: " << t.dlina << " | Диаметр: " << t.diametr
        << " | В ремонте: " << (t.v_remonte ? "Да" : "Нет");
}
istream& operator>>(istream& in, Truba& t) {
    cout << "Введите название трубы: "; getline(in >> ws, t.naimenovanie);
    cout << "Введите длину (> 0): "; t.dlina = vvod_chisla<double>(0.000001, 1e12);
    cout << "Введите диаметр трубы (500, 700, 1000 или 1400 мм): ";
    while (true) {
        t.diametr = vvod_chisla<double>(500, 1400);
        if (t.diametr == 500 || t.diametr == 700 ||
            t.diametr == 1000 || t.diametr == 1400) break;
        cout << "Допустимые диаметры: 500, 700, 1000 или 1400 мм. Повторите ввод: ";
    }
    cout << "В ремонте? (1 - да, 0 - нет): "; t.v_remonte = vvod_chisla<int>(0,1) == 1;
    return in;
}
ofstream& operator<<(ofstream& out, const Truba& t) {
    out << t.unikalny_id << '\n' << t.naimenovanie << '\n'
        << t.dlina << '\n' << t.diametr << '\n' << t.v_remonte << '\n';
    return out;
}
ifstream& operator>>(ifstream& in, Truba& t) {
    in >> t.unikalny_id; getline(in >> ws, t.naimenovanie);
    in >> t.dlina >> t.diametr >> t.v_remonte;
    if (in) Truba::sleduyushchiy_id = max(Truba::sleduyushchiy_id, t.unikalny_id + 1);
    return in;
}

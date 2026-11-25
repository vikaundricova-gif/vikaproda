#include "upravlenie.hpp"
#include "utils.hpp"
#include "zhurnal.hpp"
#include <iostream>
#include <fstream>
#include <algorithm>
using namespace std;

void Upravlenie::dobavit_trubu() {
    Truba t; cin >> t; spisok_trub.emplace(t.getId(), t);
    zapisat_v_zhurnal("Добавлена труба ID: " + to_string(t.getId()));
    cout << "Труба успешно добавлена с ID: " << t.getId() << "\n";
}
void Upravlenie::dobavit_stantsiyu() {
    Stantsiya s; cin >> s; spisok_stantsiy.emplace(s.getId(), s);
    zapisat_v_zhurnal("Добавлена станция ID: " + to_string(s.getId()));
    cout << "Станция успешно добавлена с ID: " << s.getId() << "\n";
}
void Upravlenie::vyvesti_vse() const {
    cout << "\nСПИСОК ТРУБ:\n";
    if (spisok_trub.empty()) cout << "Нет труб.\n";
    for (const auto& [id, t] : spisok_trub) cout << t << '\n';
    cout << "\nСПИСОК СТАНЦИЙ:\n";
    if (spisok_stantsiy.empty()) cout << "Нет станций.\n";
    for (const auto& [id, s] : spisok_stantsiy) cout << s << '\n';
    zapisat_v_zhurnal("Просмотр всех объектов");
}
void Upravlenie::redaktirovat_trubu() {
    cout << "Введите ID трубы: "; int id = vvod_chisla<int>(1, 1000000000);
    auto it = spisok_trub.find(id);
    if (it == spisok_trub.end()) cout << "Труба с таким ID не найдена.\n";
    else { it->second.edit(); zapisat_v_zhurnal("Изменена труба ID: " + to_string(id)); cout << it->second << '\n'; }
}
void Upravlenie::redaktirovat_stantsiyu() {
    cout << "Введите ID станции: "; int id = vvod_chisla<int>(1, 1000000000);
    auto it = spisok_stantsiy.find(id);
    if (it == spisok_stantsiy.end()) cout << "Станция с таким ID не найдена.\n";
    else { it->second.edit(); zapisat_v_zhurnal("Изменена станция ID: " + to_string(id)); cout << it->second << '\n'; }
}
void Upravlenie::udalit_obekt() {
    cout << "Что удалить? 1 - трубу, 2 - станцию: "; int tip = vvod_chisla<int>(1,2);
    cout << "Введите ID: "; int id = vvod_chisla<int>(1,1000000000);
    size_t udalenno = tip == 1 ? spisok_trub.erase(id) : spisok_stantsiy.erase(id);
    if (udalenno) { cout << "Объект удалён.\n"; zapisat_v_zhurnal("Удалён объект ID: " + to_string(id)); }
    else cout << "Объект с таким ID не найден.\n";
}
unordered_set<int> Upravlenie::poisk_trub() const {
    cout << "Поиск труб: 1 - по названию, 2 - по статусу ремонта: ";
    int vybor = vvod_chisla<int>(1,2);
    if (vybor == 1) { string zapros; cout << "Введите название или часть: "; getline(cin >> ws, zapros); return nayti_po_filtru(spisok_trub, proverit_trubu_po_nazvaniyu, zapros); }
    cout << "Искать в ремонте? (1 - да, 0 - нет): "; bool status = vvod_chisla<int>(0,1) == 1;
    return nayti_po_filtru(spisok_trub, proverit_trubu_po_remontu, status);
}
unordered_set<int> Upravlenie::poisk_stantsiy() const {
    cout << "Поиск станций: 1 - по названию, 2 - по проценту незадействованных цехов: ";
    int vybor = vvod_chisla<int>(1,2);
    if (vybor == 1) { string zapros; cout << "Введите название или часть: "; getline(cin >> ws, zapros); return nayti_po_filtru(spisok_stantsiy, proverit_stantsiyu_po_nazvaniyu, zapros); }
    cout << "Введите минимальный процент (0-100): "; double protsent = vvod_chisla<double>(0,100);
    return nayti_po_filtru(spisok_stantsiy, proverit_stantsiyu_po_protsentu, protsent);
}
void Upravlenie::vyvesti_truby(const unordered_set<int>& ids) const {
    if (ids.empty()) { cout << "Ничего не найдено.\n"; return; }
    for (int id : ids) cout << spisok_trub.at(id) << '\n';
}
void Upravlenie::vyvesti_stantsii(const unordered_set<int>& ids) const {
    if (ids.empty()) { cout << "Ничего не найдено.\n"; return; }
    for (int id : ids) cout << spisok_stantsiy.at(id) << '\n';
}
void Upravlenie::paketnoe_redaktirovanie_trub() {
    auto naydennye = poisk_trub();
    if (naydennye.empty()) { cout << "Трубы не найдены.\n"; return; }
    cout << "Найденные трубы:\n";
    for (int id : naydennye) cout << spisok_trub.at(id) << '\n';
    cout << "1 - выбрать все, 2 - выбрать по ID: "; int vybor = vvod_chisla<int>(1,2);
    unordered_set<int> vybrannye = naydennye;
    if (vybor == 2) {
        vybrannye.clear();
        while (true) {
            cout << "Введите ID из найденных (0 - закончить): "; int id = vvod_chisla<int>(0,1000000000);
            if (id == 0) break;
            if (naydennye.count(id)) vybrannye.insert(id); else cout << "Такого ID нет среди найденных.\n";
        }
    }
    if (vybrannye.empty()) { cout << "Ничего не выбрано.\n"; return; }
    cout << "1 - убрать из ремонта, 2 - отправить в ремонт, 3 - удалить: "; int deystvie = vvod_chisla<int>(1,3);
    for (int id : vybrannye) {
        if (deystvie == 3) spisok_trub.erase(id);
        else spisok_trub.at(id).editRepair(deystvie == 2);
    }
    zapisat_v_zhurnal("Пакетное редактирование труб");
    cout << "Обработано труб: " << vybrannye.size() << '\n';
}
void Upravlenie::sohranit_dannyye() const {
    string imya_fayla; cout << "Введите имя файла для сохранения: "; getline(cin >> ws, imya_fayla);
    ofstream fout(imya_fayla);
    if (!fout) { cout << "Ошибка открытия файла для записи!\n"; return; }
    fout << spisok_trub.size() << '\n';
    for (const auto& [id,t] : spisok_trub) fout << t;
    fout << spisok_stantsiy.size() << '\n';
    for (const auto& [id,s] : spisok_stantsiy) fout << s;
    cout << "Данные успешно сохранены.\n";
    zapisat_v_zhurnal("Сохранение в файл: " + imya_fayla);
}
void Upravlenie::zagruzit_dannyye() {
    string imya_fayla; cout << "Введите имя файла для загрузки: "; getline(cin >> ws, imya_fayla);
    ifstream fin(imya_fayla);
    if (!fin) { cout << "Ошибка открытия файла для чтения!\n"; return; }
    unordered_map<int,Truba> novye_truby;
    unordered_map<int,Stantsiya> novye_stantsii;
    int kolichestvo;
    if (!(fin >> kolichestvo) || kolichestvo < 0) { cout << "Ошибка формата файла.\n"; return; }
    for (int i=0; i<kolichestvo; ++i) { Truba t; if (!(fin >> t)) { cout << "Ошибка чтения труб.\n"; return; } novye_truby.emplace(t.getId(),t); }
    if (!(fin >> kolichestvo) || kolichestvo < 0) { cout << "Ошибка формата файла.\n"; return; }
    for (int i=0; i<kolichestvo; ++i) { Stantsiya s; if (!(fin >> s)) { cout << "Ошибка чтения станций.\n"; return; } novye_stantsii.emplace(s.getId(),s); }
    spisok_trub.swap(novye_truby); spisok_stantsiy.swap(novye_stantsii);
    zapisat_v_zhurnal("Загрузка из файла: " + imya_fayla);
    cout << "Данные успешно загружены.\n";
}

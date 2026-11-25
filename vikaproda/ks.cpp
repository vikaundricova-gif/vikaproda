#include "ks.hpp"
#include "utils.hpp"
#include "zhurnal.hpp"
#include <algorithm>
using namespace std;

int KS::sleduyushchiy_id = 1;
unordered_map<int, KS> KS::spisok_ks;
KS::KS() : unikalny_id(sleduyushchiy_id++), vsego_tsekhov(0), rabotayushchikh_tsekhov(0), koeff_effektivnosti(0) {}
int KS::getId() const { return unikalny_id; }
double KS::protsent_nezadeystvovannykh() const {
    return vsego_tsekhov > 0 ? (vsego_tsekhov-rabotayushchikh_tsekhov)*100.0/vsego_tsekhov : 0.0;
}
void KS::edit() {
    cout << "Сколько цехов работает? (0-" << vsego_tsekhov << "): ";
    rabotayushchikh_tsekhov = vvod_chisla<int>(0, vsego_tsekhov);
}
void KS::dobavit() {
    KS ks; cin >> ks; spisok_ks.emplace(ks.getId(),ks);
    zapisat_v_zhurnal("Добавлена КС ID: " + to_string(ks.getId()));
}
void KS::vyvesti_vse() {
    if (spisok_ks.empty()) { cout << "КС пока нет.\n"; return; }
    for (const auto& [id,ks] : spisok_ks) cout << ks << '\n';
}
void KS::redaktirovat() {
    cout << "Введите ID КС: "; int id = vvod_chisla<int>(1,1000000000);
    auto it = spisok_ks.find(id);
    if (it == spisok_ks.end()) cout << "КС не найдена.\n";
    else { it->second.edit(); cout << it->second << '\n'; zapisat_v_zhurnal("Изменена КС ID: " + to_string(id)); }
}
void KS::udalit() {
    cout << "Введите ID КС: "; int id = vvod_chisla<int>(1,1000000000);
    if (spisok_ks.erase(id)) { cout << "КС удалена.\n"; zapisat_v_zhurnal("Удалена КС ID: " + to_string(id)); }
    else cout << "КС не найдена.\n";
}
void KS::poisk() {
    cout << "1 - по названию, 2 - по проценту незадействованных цехов: ";
    int vybor = vvod_chisla<int>(1,2); bool naydeno = false;
    if (vybor == 1) {
        string zapros; cout << "Введите название или часть: "; getline(cin >> ws,zapros);
        for (const auto& [id,ks] : spisok_ks)
            if (ks.naimenovanie.find(zapros) != string::npos) { cout << ks << '\n'; naydeno = true; }
    } else {
        cout << "Минимальный процент (0-100): "; double p = vvod_chisla<double>(0,100);
        for (const auto& [id,ks] : spisok_ks)
            if (ks.protsent_nezadeystvovannykh() >= p) { cout << ks << '\n'; naydeno = true; }
    }
    if (!naydeno) cout << "Ничего не найдено.\n";
}
void KS::sohranit_dannyye() {
    string imya; cout << "Файл для КС: "; getline(cin >> ws,imya);
    ofstream fout(imya); if (!fout) { cout << "Не удалось открыть файл.\n"; return; }
    fout << spisok_ks.size() << '\n'; for (const auto& [id,ks] : spisok_ks) fout << ks;
    cout << "КС сохранены.\n";
}
void KS::zagruzit_dannyye() {
    string imya; cout << "Файл с КС: "; getline(cin >> ws,imya);
    ifstream fin(imya); if (!fin) { cout << "Не удалось открыть файл.\n"; return; }
    int n; if (!(fin >> n) || n < 0) { cout << "Неверный файл.\n"; return; }
    unordered_map<int,KS> novye;
    for (int i=0; i<n; ++i) { KS ks; if (!(fin >> ks)) { cout << "Ошибка чтения.\n"; return; } novye.emplace(ks.getId(),ks); }
    spisok_ks.swap(novye); cout << "КС загружены.\n";
}
ostream& operator<<(ostream& out, const KS& ks) {
    return out << "ID: " << ks.unikalny_id << " | Название: " << ks.naimenovanie
        << " | Всего цехов: " << ks.vsego_tsekhov << " | Работающих: " << ks.rabotayushchikh_tsekhov
        << " | Незадействовано (%): " << ks.protsent_nezadeystvovannykh()
        << " | Эффективность: " << ks.koeff_effektivnosti;
}
istream& operator>>(istream& in, KS& ks) {
    cout << "Название КС: "; getline(in >> ws,ks.naimenovanie);
    cout << "Всего цехов (> 0): "; ks.vsego_tsekhov = vvod_chisla<int>(1,1000000);
    cout << "Работающих цехов: "; ks.rabotayushchikh_tsekhov = vvod_chisla<int>(0,ks.vsego_tsekhov);
    cout << "Коэффициент эффективности: "; ks.koeff_effektivnosti = vvod_chisla<double>(0,1e12);
    return in;
}
ofstream& operator<<(ofstream& out, const KS& ks) {
    out << ks.unikalny_id << '\n' << ks.naimenovanie << '\n'
        << ks.vsego_tsekhov << '\n' << ks.rabotayushchikh_tsekhov << '\n'
        << ks.koeff_effektivnosti << '\n';
    return out;
}
ifstream& operator>>(ifstream& in, KS& ks) {
    in >> ks.unikalny_id; getline(in >> ws,ks.naimenovanie);
    in >> ks.vsego_tsekhov >> ks.rabotayushchikh_tsekhov >> ks.koeff_effektivnosti;
    if (in) KS::sleduyushchiy_id = max(KS::sleduyushchiy_id,ks.unikalny_id+1);
    return in;
}

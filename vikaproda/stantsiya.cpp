#include "stantsiya.hpp"
#include "utils.hpp"
#include "zhurnal.hpp"
#include <algorithm>
using namespace std;

int Stantsiya::sleduyushchiy_id = 1;
Stantsiya::Stantsiya() : unikalny_id(sleduyushchiy_id++), vsego_tsekhov(0), rabotayushchikh_tsekhov(0), koeff_effektivnosti(0) {}
int Stantsiya::getId() const { return unikalny_id; }
void Stantsiya::sbrosit_id() { sleduyushchiy_id = 1; }
double Stantsiya::protsent_nezadeystvovannykh() const {
    return vsego_tsekhov > 0 ? (vsego_tsekhov - rabotayushchikh_tsekhov) * 100.0 / vsego_tsekhov : 0.0;
}
void Stantsiya::edit() {
    cout << "Изменение числа работающих цехов. Сейчас работает: " << rabotayushchikh_tsekhov << '\n';
    cout << "Введите новое количество (0-" << vsego_tsekhov << "): ";
    rabotayushchikh_tsekhov = vvod_chisla<int>(0, vsego_tsekhov);
}
ostream& operator<<(ostream& out, const Stantsiya& s) {
    out << "ID: " << s.unikalny_id << " | Название: " << s.naimenovanie
        << " | Всего цехов: " << s.vsego_tsekhov << " | Работающих: " << s.rabotayushchikh_tsekhov
        << " | Незадействовано (%): " << s.protsent_nezadeystvovannykh()
        << " | Эффективность: " << s.koeff_effektivnosti;
    return out;
}
istream& operator>>(istream& in, Stantsiya& s) {
    cout << "Введите название станции: "; getline(in >> ws, s.naimenovanie);
    cout << "Введите общее количество цехов (> 0): "; s.vsego_tsekhov = vvod_chisla<int>(1, 1000000);
    cout << "Введите количество работающих цехов: "; s.rabotayushchikh_tsekhov = vvod_chisla<int>(0, s.vsego_tsekhov);
    cout << "Введите коэффициент эффективности (>= 0): "; s.koeff_effektivnosti = vvod_chisla<double>(0.0, 1e12);
    return in;
}
ofstream& operator<<(ofstream& out, const Stantsiya& s) {
    out << s.unikalny_id << '\n' << s.naimenovanie << '\n' << s.vsego_tsekhov << '\n'
        << s.rabotayushchikh_tsekhov << '\n' << s.koeff_effektivnosti << '\n';
    return out;
}
ifstream& operator>>(ifstream& in, Stantsiya& s) {
    in >> s.unikalny_id; getline(in >> ws, s.naimenovanie);
    in >> s.vsego_tsekhov >> s.rabotayushchikh_tsekhov >> s.koeff_effektivnosti;
    if (in) Stantsiya::sleduyushchiy_id = max(Stantsiya::sleduyushchiy_id, s.unikalny_id + 1);
    return in;
}
bool proverit_stantsiyu_po_nazvaniyu(const Stantsiya& s, const string& zapros) { return s.naimenovanie.find(zapros) != string::npos; }
bool proverit_stantsiyu_po_protsentu(const Stantsiya& s, double protsent) { return s.protsent_nezadeystvovannykh() >= protsent; }

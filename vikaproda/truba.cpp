#include "truba.hpp"
#include "utils.hpp"
#include "zhurnal.hpp"
#include <algorithm>
using namespace std;

int Truba::sleduyushchiy_id = 1;
Truba::Truba() : unikalny_id(sleduyushchiy_id++), dlina(0), diametr(0), v_remonte(false) {}
int Truba::getId() const { return unikalny_id; }
void Truba::sbrosit_id() { sleduyushchiy_id = 1; }
void Truba::editRepair(bool value) { v_remonte = value; }
void Truba::edit() {
    cout << "Изменение статуса трубы: 1 - в ремонте, 0 - работает: ";
    editRepair(vvod_chisla<int>(0, 1) == 1);
}
ostream& operator<<(ostream& out, const Truba& t) {
    out << "ID: " << t.unikalny_id << " | Название: " << t.naimenovanie
        << " | Длина: " << t.dlina << " | Диаметр: " << t.diametr
        << " | В ремонте: " << (t.v_remonte ? "Да" : "Нет");
    return out;
}
istream& operator>>(istream& in, Truba& t) {
    cout << "Введите название трубы: "; getline(in >> ws, t.naimenovanie);
    cout << "Введите длину трубы (> 0): "; t.dlina = vvod_chisla<double>(0.000001, 1e12);
    cout << "Введите диаметр трубы (> 0): "; t.diametr = vvod_chisla<double>(0.000001, 1e12);
    cout << "Находится ли труба в ремонте? (1 - да, 0 - нет): ";
    t.v_remonte = vvod_chisla<int>(0, 1) == 1;
    return in;
}
ofstream& operator<<(ofstream& out, const Truba& t) {
    out << t.unikalny_id << '\n' << t.naimenovanie << '\n' << t.dlina << '\n' << t.diametr << '\n' << t.v_remonte << '\n';
    return out;
}
ifstream& operator>>(ifstream& in, Truba& t) {
    in >> t.unikalny_id; getline(in >> ws, t.naimenovanie);
    in >> t.dlina >> t.diametr >> t.v_remonte;
    if (in) Truba::sleduyushchiy_id = max(Truba::sleduyushchiy_id, t.unikalny_id + 1);
    return in;
}
bool proverit_trubu_po_nazvaniyu(const Truba& t, const string& zapros) { return t.naimenovanie.find(zapros) != string::npos; }
bool proverit_trubu_po_remontu(const Truba& t, bool status) { return t.v_remonte == status; }

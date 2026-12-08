#include "gazotransportnaya_set.hpp"
#include "truba.hpp"
#include "ks.hpp"
#include "utils.hpp"

#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <tuple>
#include <vector>

using namespace std;

bool GazotransportnayaSet::est_put(int nachalo, int konec) const {
    queue<int> ochered;
    set<int> poseshcheno;
    ochered.push(nachalo);
    poseshcheno.insert(nachalo);

    while (!ochered.empty()) {
        int tekushchaya = ochered.front();
        ochered.pop();

        for (const auto& svyaz : soedineniya) {
            int vhod = get<0>(svyaz);
            int vyhod = get<1>(svyaz);

            if (vhod == tekushchaya) {
                if (vyhod == konec) return true;
                if (poseshcheno.insert(vyhod).second) {
                    ochered.push(vyhod);
                }
            }
        }
    }
    return false;
}

void GazotransportnayaSet::soedinit_ks() {
    if (KS::spisok_ks.size() < 2) {
        cout << "Для соединения необходимо добавить минимум две КС.\n";
        return;
    }

    cout << "Введите ID КС входа: ";
    int vhod = vvod_chisla<int>(1, 1000000000);
    cout << "Введите ID КС выхода: ";
    int vyhod = vvod_chisla<int>(1, 1000000000);

    if (KS::spisok_ks.find(vhod) == KS::spisok_ks.end() ||
        KS::spisok_ks.find(vyhod) == KS::spisok_ks.end()) {
        cout << "Указанная КС не найдена.\n";
        return;
    }
    if (vhod == vyhod) {
        cout << "Нельзя соединить КС саму с собой.\n";
        return;
    }
    if (est_put(vyhod, vhod)) {
        cout << "Соединение создаст цикл. Операция отменена.\n";
        return;
    }

    cout << "Введите диаметр трубы (500, 700, 1000 или 1400 мм): ";
    int diametr;
    while (true) {
        diametr = vvod_chisla<int>(500, 1400);
        if (diametr == 500 || diametr == 700 ||
            diametr == 1000 || diametr == 1400) {
            break;
        }
        cout << "Допустимы только диаметры 500, 700, 1000 и 1400 мм: ";
    }

    for (auto& [nomer, truba] : Truba::spisok_trub) {
        bool zanyata = false;
        for (const auto& svyaz : soedineniya) {
            if (get<2>(svyaz) == nomer) {
                zanyata = true;
                break;
            }
        }

        if (!zanyata && !truba.v_remonte && truba.diametr == diametr) {
            soedineniya.emplace_back(vhod, vyhod, nomer);
            cout << "КС соединены трубой ID " << nomer << ".\n";
            return;
        }
    }

    // Если свободной трубы нужного диаметра нет, создаём новую.
    Truba novaya_truba;
    novaya_truba.naimenovanie = "Труба газотранспортной сети";
    novaya_truba.dlina = 1.0;
    novaya_truba.diametr = diametr;
    novaya_truba.v_remonte = false;
    int nomer_truby = novaya_truba.getId();
    Truba::spisok_trub.emplace(nomer_truby, novaya_truba);
    soedineniya.emplace_back(vhod, vyhod, nomer_truby);

    cout << "Создана и подключена новая труба ID " << nomer_truby
         << " диаметром " << diametr << " мм.\n";
}

void GazotransportnayaSet::topologicheskaya_sortirovka() const {
    if (KS::spisok_ks.empty()) {
        cout << "Нет КС для сортировки.\n";
        return;
    }

    map<int, int> stepen_vhoda;
    for (const auto& [nomer, stanciya] : KS::spisok_ks) {
        stepen_vhoda[nomer] = 0;
    }
    for (const auto& svyaz : soedineniya) {
        ++stepen_vhoda[get<1>(svyaz)];
    }

    // Множество обеспечивает стабильный порядок КС с одинаковой степенью входа.
    set<int> ochered;
    for (const auto& [nomer, stepen] : stepen_vhoda) {
        if (stepen == 0) ochered.insert(nomer);
    }

    vector<int> poryadok;
    while (!ochered.empty()) {
        int tekushchaya = *ochered.begin();
        ochered.erase(ochered.begin());
        poryadok.push_back(tekushchaya);

        for (const auto& svyaz : soedineniya) {
            if (get<0>(svyaz) == tekushchaya) {
                int sleduyushchaya = get<1>(svyaz);
                --stepen_vhoda[sleduyushchaya];
                if (stepen_vhoda[sleduyushchaya] == 0) {
                    ochered.insert(sleduyushchaya);
                }
            }
        }
    }

    if (poryadok.size() != KS::spisok_ks.size()) {
        cout << "Топологическая сортировка невозможна: в графе есть цикл.\n";
        return;
    }

    cout << "Топологический порядок КС: ";
    for (int nomer : poryadok) cout << nomer << " ";
    cout << '\n';
}

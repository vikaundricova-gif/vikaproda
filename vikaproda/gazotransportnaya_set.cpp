#include "gazotransportnaya_set.hpp"
#include "truba.hpp"
#include "ks.hpp"
#include "utils.hpp"
#include "zhurnal.hpp"

#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <string>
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

        for (const auto& svyaz : svyazi) {
            if (KS::spisok_ks.find(svyaz.ks_vhod) == KS::spisok_ks.end() ||
                KS::spisok_ks.find(svyaz.ks_vyhod) == KS::spisok_ks.end() ||
                Truba::spisok_trub.find(svyaz.nomer_truby) == Truba::spisok_trub.end()) {
                continue;
            }
            if (svyaz.ks_vhod == tekushchaya) {
                if (svyaz.ks_vyhod == konec) return true;
                if (poseshcheno.insert(svyaz.ks_vyhod).second) {
                    ochered.push(svyaz.ks_vyhod);
                }
            }
        }
    }
    return false;
}

void GazotransportnayaSet::soedinit_ks() {
    if (KS::spisok_ks.size() < 2) {
        cout << "Для соединения необходимо добавить минимум две КС.\n";
        zapisat_v_zhurnal("Соединение КС невозможно: недостаточно станций");
        return;
    }

    cout << "Введите ID КС входа: ";
    int vhod = vvod_chisla<int>(1, 1000000000);
    cout << "Введите ID КС выхода: ";
    int vyhod = vvod_chisla<int>(1, 1000000000);

    if (KS::spisok_ks.find(vhod) == KS::spisok_ks.end() ||
        KS::spisok_ks.find(vyhod) == KS::spisok_ks.end()) {
        cout << "Указанная КС не найдена.\n";
        zapisat_v_zhurnal("Не удалось соединить КС: станция не найдена");
        return;
    }
    if (vhod == vyhod || est_put(vyhod, vhod)) {
        cout << "Соединение создаст цикл. Операция отменена.\n";
        zapisat_v_zhurnal("Отменено соединение КС из-за образования цикла");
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
        for (const auto& svyaz : svyazi) {
            if (svyaz.nomer_truby == nomer) {
                zanyata = true;
                break;
            }
        }

        if (!zanyata && !truba.v_remonte && truba.diametr == diametr) {
            svyazi.push_back({ vhod, vyhod, nomer });
            cout << "КС соединены трубой ID " << nomer << ".\n";
            zapisat_v_zhurnal("КС " + to_string(vhod) + " и " +
                to_string(vyhod) + " соединены трубой ID " + to_string(nomer));
            return;
        }
    }

    Truba novaya_truba;
    cout << "Свободной трубы нужного диаметра нет. Создание новой трубы.\n";
    cout << "Введите название трубы: ";
    getline(cin >> ws, novaya_truba.naimenovanie);
    cout << "Введите длину трубы (> 0 км): ";
    novaya_truba.dlina = vvod_chisla<double>(0.000001, 1e12);
    novaya_truba.diametr = diametr;
    novaya_truba.v_remonte = false;

    int nomer_truby = novaya_truba.getId();
    Truba::spisok_trub.emplace(nomer_truby, novaya_truba);
    svyazi.push_back({ vhod, vyhod, nomer_truby });

    cout << "Создана и подключена новая труба ID " << nomer_truby
         << " диаметром " << diametr << " мм.\n";
    zapisat_v_zhurnal("Создана труба ID " + to_string(nomer_truby) +
        " и соединены КС " + to_string(vhod) + " и " + to_string(vyhod));
}

void GazotransportnayaSet::topologicheskaya_sortirovka() const {
    if (KS::spisok_ks.empty()) {
        cout << "Нет КС для сортировки.\n";
        zapisat_v_zhurnal("Топологическая сортировка невозможна: нет станций");
        return;
    }

    map<int, int> stepen_vhoda;
    for (const auto& [nomer, stanciya] : KS::spisok_ks) {
        stepen_vhoda[nomer] = 0;
    }
    for (const auto& svyaz : svyazi) {
        if (KS::spisok_ks.find(svyaz.ks_vhod) != KS::spisok_ks.end() &&
            KS::spisok_ks.find(svyaz.ks_vyhod) != KS::spisok_ks.end() &&
            Truba::spisok_trub.find(svyaz.nomer_truby) != Truba::spisok_trub.end()) {
            ++stepen_vhoda[svyaz.ks_vyhod];
        }
    }

    queue<int> ochered;
    for (const auto& [nomer, stepen] : stepen_vhoda) {
        if (stepen == 0) ochered.push(nomer);
    }

    vector<int> poryadok;
    while (!ochered.empty()) {
        int tekushchaya = ochered.front();
        ochered.pop();
        poryadok.push_back(tekushchaya);

        for (const auto& svyaz : svyazi) {
            if (KS::spisok_ks.find(svyaz.ks_vhod) == KS::spisok_ks.end() ||
                KS::spisok_ks.find(svyaz.ks_vyhod) == KS::spisok_ks.end() ||
                Truba::spisok_trub.find(svyaz.nomer_truby) == Truba::spisok_trub.end()) {
                continue;
            }
            if (svyaz.ks_vhod == tekushchaya) {
                --stepen_vhoda[svyaz.ks_vyhod];
                if (stepen_vhoda[svyaz.ks_vyhod] == 0) {
                    ochered.push(svyaz.ks_vyhod);
                }
            }
        }
    }

    if (poryadok.size() != KS::spisok_ks.size()) {
        cout << "Топологическая сортировка невозможна: в графе есть цикл.\n";
        zapisat_v_zhurnal("Топологическая сортировка: обнаружен цикл");
        return;
    }

    cout << "Топологический порядок КС: ";
    for (int nomer : poryadok) cout << nomer << " ";
    cout << '\n';
    zapisat_v_zhurnal("Выполнена топологическая сортировка газотранспортной сети");
}

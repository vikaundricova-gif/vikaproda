#include "gazotransportnaya_set.hpp"
#include "truba.hpp"
#include "ks.hpp"
#include "utils.hpp"
#include "zhurnal.hpp"
#include "Graph.h"
#include "Participants.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <functional>

#include <iostream>
#include <fstream>
#include <unordered_map>
#include <unordered_set>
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
        cout << "Введите только 500, 700, 1000 или 1400: ";
    }

    // Собираем все свободные трубы выбранного диаметра и показываем их длину.
    vector<int> dostupnye_truby;
    for (const auto& [nomer, truba] : Truba::spisok_trub) {
        bool zanyata = false;
        for (const auto& svyaz : svyazi) {
            if (svyaz.nomer_truby == nomer) {
                zanyata = true;
                break;
            }
        }

        if (!zanyata && truba.diametr == diametr && !truba.v_remonte) {
            dostupnye_truby.push_back(nomer);
        }
    }

    if (!dostupnye_truby.empty()) {
        sort(dostupnye_truby.begin(), dostupnye_truby.end());

        cout << "\nСвободные трубы диаметром " << diametr << " мм:\n";
        for (size_t i = 0; i < dostupnye_truby.size(); ++i) {
            const Truba& truba = Truba::spisok_trub.at(dostupnye_truby[i]);
            cout << i + 1 << ". ID " << dostupnye_truby[i]
                 << " | " << truba.naimenovanie
                 << " | длина: " << truba.dlina << " км\n";
        }

        cout << "Выберите номер трубы из списка (0 — создать новую): ";
        int vybor = vvod_chisla<int>(0, static_cast<int>(dostupnye_truby.size()));

        if (vybor > 0) {
            int nomer = dostupnye_truby[vybor - 1];
            const Truba& truba = Truba::spisok_trub.at(nomer);
            svyazi.push_back({ vhod, vyhod, nomer });
            cout << "КС " << vhod << " и " << vyhod
                 << " соединены трубой ID " << nomer
                 << ", длина " << truba.dlina << " км.\n";
            zapisat_v_zhurnal("КС " + to_string(vhod) + " и " +
                to_string(vyhod) + " соединены выбранной трубой ID " +
                to_string(nomer));
            return;
        }
    } else {
        cout << "Свободных труб диаметром " << diametr
             << " мм нет. Будет создана новая труба.\n";
    }

    Truba novaya_truba;
    cout << "Введите название трубы: ";
    getline(cin >> ws, novaya_truba.naimenovanie);
    cout << "Введите длину трубы в километрах (например, 0.5 для 500 метров): ";
    novaya_truba.dlina = vvod_chisla<double>(0.000001, 1e12);
    novaya_truba.diametr = diametr;
    novaya_truba.v_remonte = false;

    int nomer_truby = novaya_truba.getId();
    Truba::spisok_trub.emplace(nomer_truby, novaya_truba);
    svyazi.push_back({ vhod, vyhod, nomer_truby });

    cout << "Создана и подключена новая труба ID " << nomer_truby
         << " диаметром " << diametr << " мм, длина "
         << novaya_truba.dlina << " км.\n";
    zapisat_v_zhurnal("Создана труба ID " + to_string(nomer_truby) +
        " и соединены КС " + to_string(vhod) + " и " + to_string(vyhod));
}

void GazotransportnayaSet::udalit_ks() {
    if (KS::spisok_ks.empty()) {
        cout << "КС пока нет.\\n";
        return;
    }

    cout << "Введите ID КС, которую нужно удалить: ";
    int id = vvod_chisla<int>(1, 1000000000);
    auto it_ks = KS::spisok_ks.find(id);
    if (it_ks == KS::spisok_ks.end()) {
        cout << "КС не найдена.\\n";
        return;
    }

    vector<Svyaz> svyazi_ks;
    for (const auto& svyaz : svyazi) {
        if (svyaz.ks_vhod == id || svyaz.ks_vyhod == id) {
            svyazi_ks.push_back(svyaz);
        }
    }

    bool est_tekushchiy_potok = false;
    cout << "\\nПроверка движения газа через КС ID " << id << ":\\n";
    for (const auto& svyaz : svyazi_ks) {
        auto it_truby = Truba::spisok_trub.find(svyaz.nomer_truby);
        if (it_truby == Truba::spisok_trub.end()) {
            continue;
        }

        const Truba& truba = it_truby->second;
        if (!truba.v_remonte) {
            if (!est_tekushchiy_potok) {
                cout << "ВНИМАНИЕ: по модели сети через эту КС проходит газ "
                     << "по следующим действующим связям:\\n";
            }
            est_tekushchiy_potok = true;
            cout << "  Труба ID " << svyaz.nomer_truby
                 << " (КС " << svyaz.ks_vhod << " -> КС " << svyaz.ks_vyhod
                 << "), труба работает.\\n";
        } else {
            cout << "  Труба ID " << svyaz.nomer_truby
                 << " (КС " << svyaz.ks_vhod << " -> КС " << svyaz.ks_vyhod
                 << ") находится в ремонте; движение газа по ней не учитывается.\\n";
        }
    }

    if (!est_tekushchiy_potok) {
        cout << "Действующих потоков газа через КС не обнаружено.\\n";
    }

    cout << "\\nУдаление КС также удалит все связи с ней. Продолжить?\\n"
         << "1. Да, удалить\\n"
         << "0. Нет, отменить\\n"
         << "Ваш выбор: ";
    if (vvod_chisla<int>(0, 1) == 0) {
        cout << "Удаление КС отменено.\\n";
        zapisat_v_zhurnal("Удаление КС ID " + to_string(id) + " отменено");
        return;
    }

    const size_t udaleno_svyazey = svyazi_ks.size();
    svyazi.erase(remove_if(svyazi.begin(), svyazi.end(),
        [id](const Svyaz& svyaz) {
            return svyaz.ks_vhod == id || svyaz.ks_vyhod == id;
        }), svyazi.end());
    KS::spisok_ks.erase(it_ks);

    cout << "КС ID " << id << " удалена. Удалено связанных соединений: "
         << udaleno_svyazey << ".\\n";
    zapisat_v_zhurnal("Удалена КС ID " + to_string(id) +
        "; удалено связей: " + to_string(udaleno_svyazey));
}

void GazotransportnayaSet::otsoedinit_trubu() {
    if (svyazi.empty()) {
        cout << "В сети нет подключённых труб.\n";
        return;
    }

    cout << "Введите ID трубы, которую нужно отключить от КС: ";
    int nomer_truby = vvod_chisla<int>(1, 1000000000);

    auto naydennaya_svyaz = find_if(svyazi.begin(), svyazi.end(),
        [nomer_truby](const Svyaz& svyaz) {
            return svyaz.nomer_truby == nomer_truby;
        });

    if (naydennaya_svyaz == svyazi.end()) {
        cout << "Эта труба не подключена к КС.\n";
        return;
    }

    cout << "Труба ID " << nomer_truby << " соединяет КС "
         << naydennaya_svyaz->ks_vhod << " и "
         << naydennaya_svyaz->ks_vyhod << ".\n";
    cout << "Вы действительно хотите отключить эту трубу?\n"
         << "1. Да, отключить\n"
         << "0. Нет, отменить\n"
         << "Ваш выбор: ";

    int podtverzhdenie = vvod_chisla<int>(0, 1);
    if (podtverzhdenie == 0) {
        cout << "Отключение трубы отменено.\n";
        zapisat_v_zhurnal("Отключение трубы ID " + to_string(nomer_truby) + " отменено");
        return;
    }

    svyazi.erase(remove_if(svyazi.begin(), svyazi.end(),
        [nomer_truby](const Svyaz& svyaz) {
            return svyaz.nomer_truby == nomer_truby;
        }), svyazi.end());

    cout << "Труба ID " << nomer_truby
         << " отсоединена от КС. Сама труба сохранена в списке труб.\n";
    zapisat_v_zhurnal("Труба ID " + to_string(nomer_truby) +
        " отсоединена от КС; объект трубы сохранён");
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




void GazotransportnayaSet::maksimalnyy_potok() const {
    if (KS::spisok_ks.size() < 2) {
        cout << "Для расчета максимального потока необходимо минимум две КС.\n";
        return;
    }

    cout << "Введите ID КС-источника: ";
    int istochnik = vvod_chisla<int>(1, 1000000000);
    cout << "Введите ID КС-стока: ";
    int stok = vvod_chisla<int>(1, 1000000000);

    if (KS::spisok_ks.find(istochnik) == KS::spisok_ks.end() ||
        KS::spisok_ks.find(stok) == KS::spisok_ks.end()) {
        cout << "Указанная КС не найдена.\n";
        return;
    }
    if (istochnik == stok) {
        cout << "Источник и сток должны быть разными КС.\n";
        return;
    }

    unordered_map<int, int> indeks;
    int n = 0;
    for (const auto& [id, stanciya] : KS::spisok_ks) {
        indeks[id] = n++;
    }

    Graph graph;
    graph.n = n;
    for (const auto& svyaz : svyazi) {
        auto it_truby = Truba::spisok_trub.find(svyaz.nomer_truby);
        if (it_truby == Truba::spisok_trub.end() ||
            indeks.find(svyaz.ks_vhod) == indeks.end() ||
            indeks.find(svyaz.ks_vyhod) == indeks.end()) {
            continue;
        }

        const Truba& truba = it_truby->second;
        long long propusknaya_sposobnost = 0;
        if (!truba.v_remonte && truba.dlina > 0 && truba.diametr > 0) {
            const double diametr_m = truba.diametr / 1000.0;
            const double dlina_m = truba.dlina * 1000.0;
            const double znachenie =
                sqrt(pow(diametr_m, 5) / dlina_m) * 1000.0;
            propusknaya_sposobnost = static_cast<long long>(znachenie);
        }

        graph.edges.push_back({
            indeks.at(svyaz.ks_vhod),
            indeks.at(svyaz.ks_vyhod),
            propusknaya_sposobnost
        });
    }

    const int source = indeks.at(istochnik);
    const int sink = indeks.at(stok);
    const long long flow1 = participant_1(graph, source, sink);
    const long long flow2 = participant_2(graph, source, sink);

    cout << "Максимальный поток (алгоритм participant_1): "
         << flow1 / 1000.0 << '\n';
    cout << "Максимальный поток (алгоритм participant_2): "
         << flow2 / 1000.0 << '\n';

    if (flow1 != flow2) {
        cout << "ВНИМАНИЕ: алгоритмы вернули разные результаты.\n";
        zapisat_v_zhurnal("Расхождение алгоритмов расчета максимального потока");
    } else {
        cout << "Результаты двух алгоритмов совпадают.\n";
        zapisat_v_zhurnal("Рассчитан максимальный поток; результаты алгоритмов совпадают");
    }
}

void GazotransportnayaSet::krat_chayshiy_put() const {
    if (KS::spisok_ks.size() < 2) {
        cout << "Для поиска пути необходимо минимум две КС.\n";
        return;
    }

    cout << "Введите ID начальной КС: ";
    int nachalo = vvod_chisla<int>(1, 1000000000);
    cout << "Введите ID конечной КС: ";
    int konec = vvod_chisla<int>(1, 1000000000);

    if (KS::spisok_ks.find(nachalo) == KS::spisok_ks.end() ||
        KS::spisok_ks.find(konec) == KS::spisok_ks.end()) {
        cout << "Указанная КС не найдена.\n";
        return;
    }

    unordered_map<int, int> indeks;
    vector<int> id_po_indeksu;
    id_po_indeksu.reserve(KS::spisok_ks.size());
    for (const auto& [id, stanciya] : KS::spisok_ks) {
        indeks[id] = static_cast<int>(id_po_indeksu.size());
        id_po_indeksu.push_back(id);
    }

    const int n = static_cast<int>(id_po_indeksu.size());
    vector<vector<pair<int, double>>> graph(n);
    for (const auto& svyaz : svyazi) {
        auto it_truby = Truba::spisok_trub.find(svyaz.nomer_truby);
        if (it_truby == Truba::spisok_trub.end() ||
            indeks.find(svyaz.ks_vhod) == indeks.end() ||
            indeks.find(svyaz.ks_vyhod) == indeks.end()) {
            continue;
        }

        const Truba& truba = it_truby->second;
        if (truba.v_remonte || truba.dlina <= 0) {
            continue; // Вес такой трубы равен бесконечности.
        }

        graph[indeks.at(svyaz.ks_vhod)].push_back(
            { indeks.at(svyaz.ks_vyhod), truba.dlina });
    }

    const int start = indeks.at(nachalo);
    const int finish = indeks.at(konec);
    const double INF = numeric_limits<double>::infinity();
    vector<double> distance(n, INF);
    vector<int> parent(n, -1);
    using QueueItem = pair<double, int>;
    priority_queue<QueueItem, vector<QueueItem>, greater<QueueItem>> queue;

    distance[start] = 0.0;
    queue.push({ 0.0, start });

    while (!queue.empty()) {
        const auto [current_distance, vertex] = queue.top();
        queue.pop();

        if (current_distance != distance[vertex]) continue;
        if (vertex == finish) break;

        for (const auto& [to, weight] : graph[vertex]) {
            const double candidate = current_distance + weight;
            if (candidate < distance[to]) {
                distance[to] = candidate;
                parent[to] = vertex;
                queue.push({ candidate, to });
            }
        }
    }

    if (!isfinite(distance[finish])) {
        cout << "Пути между этими КС нет.\n";
        zapisat_v_zhurnal("Кратчайший путь не найден");
        return;
    }

    vector<int> route;
    for (int vertex = finish; vertex != -1; vertex = parent[vertex]) {
        route.push_back(id_po_indeksu[vertex]);
    }
    reverse(route.begin(), route.end());

    cout << "Кратчайший путь: " << distance[finish] << " км\n";
    cout << "Маршрут КС: ";
    for (size_t i = 0; i < route.size(); ++i) {
        if (i) cout << " -> ";
        cout << route[i];
    }
    cout << '\n';
    zapisat_v_zhurnal("Найден кратчайший путь между КС " +
        to_string(nachalo) + " и " + to_string(konec));
}

void GazotransportnayaSet::sohranit_set() const {
    string imya_fayla;
    cout << "Имя файла для сохранения сети: ";
    getline(cin >> ws, imya_fayla);

    ofstream fayl(imya_fayla);
    if (!fayl) {
        cout << "Не удалось открыть файл.\n";
        zapisat_v_zhurnal("Ошибка сохранения газотранспортной сети");
        return;
    }

    fayl << Truba::spisok_trub.size() << '\n';
    for (const auto& [nomer, truba] : Truba::spisok_trub) {
        fayl << truba.unikalny_id << '\n'
             << truba.naimenovanie << '\n'
             << truba.dlina << '\n'
             << truba.diametr << '\n'
             << truba.v_remonte << '\n';
    }

    fayl << KS::spisok_ks.size() << '\n';
    for (const auto& [nomer, stanciya] : KS::spisok_ks) {
        fayl << stanciya.unikalny_id << '\n'
             << stanciya.naimenovanie << '\n'
             << stanciya.vsego_tsekhov << '\n'
             << stanciya.rabotayushchikh_tsekhov << '\n'
             << stanciya.koeff_effektivnosti << '\n';
    }

    fayl << svyazi.size() << '\n';
    for (const auto& svyaz : svyazi) {
        fayl << svyaz.ks_vhod << ' ' << svyaz.ks_vyhod << ' '
             << svyaz.nomer_truby << '\n';
    }

    if (!fayl) {
        cout << "Ошибка записи данных.\n";
        zapisat_v_zhurnal("Ошибка записи газотранспортной сети в файл");
        return;
    }

    cout << "Трубы, КС и связи сохранены.\n";
    zapisat_v_zhurnal("Газотранспортная сеть сохранена в файл " + imya_fayla);
}

void GazotransportnayaSet::zagruzit_set() {
    string imya_fayla;
    cout << "Имя файла для загрузки сети: ";
    getline(cin >> ws, imya_fayla);

    ifstream fayl(imya_fayla);
    if (!fayl) {
        cout << "Не удалось открыть файл.\n";
        zapisat_v_zhurnal("Ошибка загрузки газотранспортной сети");
        return;
    }

    unordered_map<int, Truba> novye_truby;
    unordered_map<int, KS> novye_ks;
    vector<Svyaz> novye_svyazi;
    size_t kolichestvo = 0;
    int maksimalnyy_id_truby = 0;
    int maksimalnyy_id_ks = 0;

    if (!(fayl >> kolichestvo) || kolichestvo > 100000) {
        cout << "Неверный формат файла.\n";
        return;
    }

    for (size_t i = 0; i < kolichestvo; ++i) {
        Truba truba;
        if (!(fayl >> truba.unikalny_id)) return;
        getline(fayl >> ws, truba.naimenovanie);
        if (!(fayl >> truba.dlina >> truba.diametr >> truba.v_remonte) ||
            truba.unikalny_id <= 0 || truba.dlina <= 0 || truba.diametr <= 0 ||
            !novye_truby.emplace(truba.unikalny_id, truba).second) {
            cout << "Ошибка данных трубы в файле.\n";
            return;
        }
        maksimalnyy_id_truby = max(maksimalnyy_id_truby, truba.unikalny_id);
    }

    if (!(fayl >> kolichestvo) || kolichestvo > 100000) {
        cout << "Неверный формат файла.\n";
        return;
    }

    for (size_t i = 0; i < kolichestvo; ++i) {
        KS stanciya;
        if (!(fayl >> stanciya.unikalny_id)) return;
        getline(fayl >> ws, stanciya.naimenovanie);
        if (!(fayl >> stanciya.vsego_tsekhov >>
              stanciya.rabotayushchikh_tsekhov >> stanciya.koeff_effektivnosti) ||
            stanciya.unikalny_id <= 0 || stanciya.vsego_tsekhov <= 0 ||
            stanciya.rabotayushchikh_tsekhov < 0 ||
            stanciya.rabotayushchikh_tsekhov > stanciya.vsego_tsekhov ||
            stanciya.koeff_effektivnosti < 0 ||
            !novye_ks.emplace(stanciya.unikalny_id, stanciya).second) {
            cout << "Ошибка данных КС в файле.\n";
            return;
        }
        maksimalnyy_id_ks = max(maksimalnyy_id_ks, stanciya.unikalny_id);
    }

    if (!(fayl >> kolichestvo) || kolichestvo > 100000) {
        cout << "Неверный формат связей.\n";
        return;
    }

    unordered_set<int> zanyatye_truby;
    for (size_t i = 0; i < kolichestvo; ++i) {
        Svyaz svyaz;
        if (!(fayl >> svyaz.ks_vhod >> svyaz.ks_vyhod >> svyaz.nomer_truby) ||
            novye_ks.find(svyaz.ks_vhod) == novye_ks.end() ||
            novye_ks.find(svyaz.ks_vyhod) == novye_ks.end() ||
            novye_truby.find(svyaz.nomer_truby) == novye_truby.end() ||
            svyaz.ks_vhod == svyaz.ks_vyhod ||
            !zanyatye_truby.insert(svyaz.nomer_truby).second) {
            cout << "Обнаружена некорректная связь в файле. Загрузка отменена.\n";
            return;
        }
        novye_svyazi.push_back(svyaz);
    }

    Truba::spisok_trub.swap(novye_truby);
    KS::spisok_ks.swap(novye_ks);
    svyazi.swap(novye_svyazi);
    Truba::sleduyushchiy_id = maksimalnyy_id_truby + 1;
    KS::sleduyushchiy_id = maksimalnyy_id_ks + 1;

    cout << "Трубы, КС и связи загружены.\n";
    zapisat_v_zhurnal("Газотранспортная сеть загружена из файла " + imya_fayla);
}

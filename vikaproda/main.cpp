#define NOMINMAX
#include <iostream>
#include <fstream>
#include <sstream>
#include <streambuf>
#include <string>
#include <vector>
#include <algorithm>
#include <filesystem>
#include <windows.h>
#include "truba.hpp"
#include "ks.hpp"
#include "utils.hpp"
#include "zhurnal.hpp"
#include "gazotransportnaya_set.hpp"
using namespace std;
namespace fs = std::filesystem;

// Передаёт ввод программе и одновременно записывает его в файл истории.
class TeeInputBuffer : public streambuf {
private:
    streambuf* istochnik;
    ofstream& istoriya;

protected:
    int_type underflow() override {
        return istochnik->sgetc();
    }

    int_type uflow() override {
        int_type simvol = istochnik->sbumpc();
        if (!traits_type::eq_int_type(simvol, traits_type::eof())) {
            istoriya.put(traits_type::to_char_type(simvol));
            istoriya.flush();
        }
        return simvol;
    }

    streamsize xsgetn(char* buffer, streamsize kolichestvo) override {
        streamsize prochitano = istochnik->sgetn(buffer, kolichestvo);
        istoriya.write(buffer, prochitano);
        istoriya.flush();
        return prochitano;
    }

public:
    TeeInputBuffer(streambuf* source, ofstream& file)
        : istochnik(source), istoriya(file) {}
};

// Во время replay показывает в консоли значения, прочитанные из файла истории.
class EchoInputBuffer : public streambuf {
private:
    streambuf* istochnik;

protected:
    int_type underflow() override {
        return istochnik->sgetc();
    }

    int_type uflow() override {
        int_type simvol = istochnik->sbumpc();
        if (!traits_type::eq_int_type(simvol, traits_type::eof())) {
            cout.put(traits_type::to_char_type(simvol));
            cout.flush();
        }
        return simvol;
    }

    streamsize xsgetn(char* buffer, streamsize kolichestvo) override {
        streamsize prochitano = istochnik->sgetn(buffer, kolichestvo);
        cout.write(buffer, prochitano);
        cout.flush();
        return prochitano;
    }

public:
    explicit EchoInputBuffer(streambuf* source) : istochnik(source) {}
};

// Показывает список журналов из папки logs и выводит выбранный файл.
void vybrat_i_pokazat_zhurnal() {
    vector<fs::path> fayly_zhurnalov;
    error_code oshibka;

    if (!fs::exists("logs", oshibka) || oshibka ||
        !fs::is_directory("logs", oshibka)) {
        cout << "\nПапка logs не найдена. Журналы пока недоступны.\n";
        return;
    }

    for (const auto& element : fs::directory_iterator("logs", oshibka)) {
        if (oshibka) break;
        if (element.is_regular_file() && element.path().extension() == ".txt") {
            fayly_zhurnalov.push_back(element.path());
        }
    }

    if (oshibka) {
        cout << "\nНе удалось прочитать папку logs: " << oshibka.message() << '\n';
        return;
    }

    sort(fayly_zhurnalov.begin(), fayly_zhurnalov.end(),
        [](const fs::path& a, const fs::path& b) {
            return a.filename().string() > b.filename().string();
        });

    if (fayly_zhurnalov.empty()) {
        cout << "\nВ папке logs пока нет файлов журналов.\n";
        return;
    }

    cout << "\n========== ВЫБОР ЖУРНАЛА ==========\n";
    for (size_t i = 0; i < fayly_zhurnalov.size(); ++i) {
        cout << i + 1 << ". " << fayly_zhurnalov[i].filename().string() << '\n';
    }
    cout << "0. Вернуться в программу\nВыберите номер журнала: ";

    int vybor = vvod_chisla<int>(0, static_cast<int>(fayly_zhurnalov.size()));
    if (vybor == 0) return;

    const fs::path& vybrannyy_fayl = fayly_zhurnalov[vybor - 1];
    ifstream zhurnal(vybrannyy_fayl);
    if (!zhurnal.is_open()) {
        cout << "\nНе удалось открыть выбранный журнал.\n";
        return;
    }

    cout << "\n========== СОДЕРЖИМОЕ ЖУРНАЛА ==========\n";
    cout << "Файл: " << vybrannyy_fayl.filename().string() << "\n\n";
    string stroka;
    while (getline(zhurnal, stroka)) cout << stroka << '\n';
    cout << "\n========== КОНЕЦ ЖУРНАЛА ==========\n";
}

void menyu() {
    cout << "\nМЕНЮ:\n"
         << "1. Добавить трубу\n"
         << "2. Добавить КС\n"
         << "3. Показать трубы и КС\n"
         << "4. Изменить трубу\n"
         << "5. Изменить КС\n"
         << "6. Найти трубу\n"
         << "7. Найти КС\n"
         << "8. Пакетное изменение труб\n"
         << "9. Удалить трубу\n"
         << "10. Удалить КС\n"
         << "11. Сохранить трубы\n"
         << "12. Загрузить трубы\n"
         << "13. Сохранить КС\n"
         << "14. Загрузить КС\n"
         << "15. Соединить КС трубой\n"
         << "16. Топологическая сортировка сети\n"
         << "17. Сохранить сеть\n"
         << "18. Загрузить сеть\n"
         << "19. Отключить трубу от КС\n"
         << "20. Максимальный поток (алгоритм Диница)\n"
         << "21. Кратчайший путь между КС (алгоритм Дейкстры)\n"
         << "0. Выход\n"
         << "Выберите пункт: ";
}


void vypolnit_menyu(bool rezhim_povtora, GazotransportnayaSet& setka) {
    while (true) {
        menyu();
        int vybor = vvod_chisla<int>(0, 21);

        switch (vybor) {
        case 1: Truba::dobavit(); break;
        case 2: KS::dobavit(); break;
        case 3: Truba::vyvesti_vse(); KS::vyvesti_vse(); break;
        case 4: Truba::redaktirovat(); break;
        case 5: KS::redaktirovat(); break;
        case 6: Truba::poisk(); break;
        case 7: KS::poisk(); break;
        case 8: Truba::paketnoe_redaktirovanie(); break;
        case 9: Truba::udalit(); break;
        case 10: KS::udalit(); break;
        case 11: Truba::sohranit_dannyye(); break;
        case 12: Truba::zagruzit_dannyye(); break;
        case 13: KS::sohranit_dannyye(); break;
        case 14: KS::zagruzit_dannyye(); break;
        case 15: setka.soedinit_ks(); break;
        case 16: setka.topologicheskaya_sortirovka(); break;
        case 17: setka.sohranit_set(); break;
        case 18: setka.zagruzit_set(); break;
        case 19: setka.otsoedinit_trubu(); break;
        case 20: setka.maksimalnyy_potok(); break;
        case 21: setka.krat_chayshiy_put(); break;
        case 0:
            cout << "Выход.\n";
            zapisat_v_zhurnal("Завершение программы");
            return;
        }
    }
}

int main(int argc, char* argv[]) {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    inicializirovat_zhurnal();
    zapisat_v_zhurnal("Запуск программы");

    // При аргументе replay пользователь выбирает любой журнал из папки logs.
    if (argc > 1 && string(argv[1]) == "replay") {
        vybrat_i_pokazat_zhurnal();
    }

    GazotransportnayaSet setka;

    // Продолжаем сохранять введённые команды в отдельный файл replay.txt.
    ofstream fayl_istorii("replay.txt", ios::out | ios::app);
    if (!fayl_istorii) {
        cerr << "Не удалось открыть файл истории replay.txt.\n";
        vypolnit_menyu(false, setka);
        return 0;
    }

    streambuf* realnyy_vvod = cin.rdbuf();
    TeeInputBuffer zapis_vvoda(realnyy_vvod, fayl_istorii);
    cin.rdbuf(&zapis_vvoda);
    cin.clear();

    vypolnit_menyu(false, setka);

    cin.rdbuf(realnyy_vvod);
    return 0;
}

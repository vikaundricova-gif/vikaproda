#define NOMINMAX
#include <iostream>
#include <fstream>
#include <sstream>
#include <streambuf>
#include <string>
#include <windows.h>
#include "truba.hpp"
#include "ks.hpp"
#include "utils.hpp"
#include "zhurnal.hpp"
using namespace std;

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
         << "0. Выход\n"
         << "Выберите пункт: ";
}

// При повторе пункт 0 заканчивает воспроизведение истории,
// но не закрывает программу.
void vypolnit_menyu(bool rezhim_povtora) {
    while (true) {
        menyu();
        int vybor = vvod_chisla<int>(0, 14);

        if (rezhim_povtora && vybor == 0) {
            break;
        }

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
        case 0:
            cout << "Выход.\n";
            zapisat_v_zhurnal("Завершение программы");
            return;
        }
    }
}

// Убираем из конца истории пункт «0. Выход».
// Он нужен для завершения текущего запуска, но не должен
// прерывать воспроизведение всех действий в следующий раз.
string ubrat_konechnyy_vyhod(string istoriya) {
    while (!istoriya.empty() &&
           (istoriya.back() == '\n' || istoriya.back() == '\r')) {
        istoriya.pop_back();
    }

    size_t nachalo_posledney_stroki = istoriya.find_last_of("\r\n");
    if (nachalo_posledney_stroki == string::npos) {
        if (istoriya == "0") {
            istoriya.clear();
        }
    } else if (istoriya.substr(nachalo_posledney_stroki + 1) == "0") {
        istoriya.erase(nachalo_posledney_stroki + 1);
    }

    if (!istoriya.empty() && istoriya.back() != '\n') {
        istoriya += '\n';
    }
    return istoriya;
}

int main(int argc, char* argv[]) {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    inicializirovat_zhurnal();
    zapisat_v_zhurnal("Запуск программы");

    const string imya_fayla_istorii = "replay.txt";
    const bool nuzhen_povtor = (argc > 1 && string(argv[1]) == "replay");

    // Загружаем всю историю, накопленную за предыдущие запуски.
    string sohranennaya_istoriya;
    {
        ifstream vhodnaya_istoriya(imya_fayla_istorii, ios::binary);
        if (vhodnaya_istoriya) {
            ostringstream soderzhimoe;
            soderzhimoe << vhodnaya_istoriya.rdbuf();
            sohranennaya_istoriya = soderzhimoe.str();
        }
    }

    // Удаляем только последний пункт выхода, сохраняя все прежние действия.
    sohranennaya_istoriya = ubrat_konechnyy_vyhod(sohranennaya_istoriya);

    // Перезаписываем файл без последнего выхода, затем будем дописывать новые действия.
    {
        ofstream obnovlennaya_istoriya(imya_fayla_istorii, ios::binary | ios::trunc);
        if (obnovlennaya_istoriya) {
            obnovlennaya_istoriya << sohranennaya_istoriya;
        }
    }

    ofstream fayl_istorii(imya_fayla_istorii, ios::binary | ios::app);
    if (!fayl_istorii) {
        cerr << "Не удалось открыть файл истории replay.txt.\n";
        vypolnit_menyu(false);
        return 0;
    }

    streambuf* realnyy_vvod = cin.rdbuf();
    TeeInputBuffer zapis_vvoda(realnyy_vvod, fayl_istorii);

    if (nuzhen_povtor && !sohranennaya_istoriya.empty()) {
        // Добавляем временный пункт выхода, чтобы повтор закончился,
        // даже если предыдущий запуск был закрыт аварийно.
        string tekst_dlya_povtora = sohranennaya_istoriya + "0\n";
        istringstream vvod_istorii(tekst_dlya_povtora);

        EchoInputBuffer pokaz_vvoda(vvod_istorii.rdbuf());
        cin.rdbuf(&pokaz_vvoda);
        cin.clear();

        cout << "\n=== Повтор сохранённых действий ===\n";
        vypolnit_menyu(true);

        // Возвращаем ввод с клавиатуры и продолжаем обычную работу.
        cin.rdbuf(&zapis_vvoda);
        cin.clear();
        cout << "\n=== Повтор завершён. Можно продолжать работу. ===\n";
    } else if (nuzhen_povtor) {
        cout << "История пока пуста. Сначала запустите программу без аргумента replay и выполните действия.\n";
        cin.rdbuf(&zapis_vvoda);
        cin.clear();
    } else {
        cin.rdbuf(&zapis_vvoda);
        cin.clear();
    }

    vypolnit_menyu(false);
    return 0;
}

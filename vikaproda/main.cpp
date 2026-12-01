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

// Потоковый буфер: передаёт ввод из консоли программе
// и одновременно сохраняет все введённые символы в файл.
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

// В режиме replay пункт 0 завершает только повтор истории,
// после чего пользователь может продолжить работу с меню.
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

int main(int argc, char* argv[]) {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    inicializirovat_zhurnal();
    zapisat_v_zhurnal("Запуск программы");

    const string imya_fayla_istorii = "replay.txt";
    const bool nuzhen_povtor = (argc > 1 && string(argv[1]) == "replay");

    // Сначала читаем предыдущую историю, если запуск выполнен с аргументом replay.
    string sohranennaya_istoriya;
    if (nuzhen_povtor) {
        ifstream vhodnaya_istoriya(imya_fayla_istorii, ios::binary);
        if (vhodnaya_istoriya) {
            ostringstream soderzhimoe;
            soderzhimoe << vhodnaya_istoriya.rdbuf();
            sohranennaya_istoriya = soderzhimoe.str();
        } else {
            cout << "Файл истории пока не найден. Сначала выполните действия без аргумента replay.\n";
        }
    }

    // Новый ввод пользователя будет записываться как история следующего запуска.
    ofstream fayl_istorii(imya_fayla_istorii, ios::binary | ios::trunc);
    if (!fayl_istorii) {
        cerr << "Не удалось создать файл истории replay.txt.\n";
        vypolnit_menyu(false);
        return 0;
    }

    streambuf* realnyy_vvod = cin.rdbuf();
    TeeInputBuffer zapis_vvoda(realnyy_vvod, fayl_istorii);

    if (nuzhen_povtor && !sohranennaya_istoriya.empty()) {
        // Добавляем завершающий пункт меню на случай, если программа была закрыта аварийно.
        if (sohranennaya_istoriya.back() != '\n') {
            sohranennaya_istoriya += '\n';
        }
        sohranennaya_istoriya += "0\n";

        istringstream vvod_istorii(sohranennaya_istoriya);
        cin.rdbuf(vvod_istorii.rdbuf());
        cin.clear();

        cout << "\n=== Повтор сохранённых действий ===\n";
        vypolnit_menyu(true);

        // Возвращаем ввод с клавиатуры. После повтора можно работать дальше.
        cin.rdbuf(&zapis_vvoda);
        cin.clear();
        cout << "\n=== Повтор завершён. Можно продолжать работу. ===\n";
    } else {
        cin.rdbuf(&zapis_vvoda);
        cin.clear();
    }

    vypolnit_menyu(false);
    return 0;
}

#define NOMINMAX
#include <iostream>
#include <windows.h>
#include "truba.hpp"
#include "ks.hpp"
#include "utils.hpp"
#include "zhurnal.hpp"
using namespace std;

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
int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    inicializirovat_zhurnal();
    zapisat_v_zhurnal("Запуск программы");

    int vybor;
    do {
        menyu();
        vybor = vvod_chisla<int>(0,14);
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
            break;
        }
    } while (vybor != 0);
    return 0;
}

#define NOMINMAX
#include <iostream>
#include <windows.h>
#include "upravlenie.hpp"
#include "utils.hpp"
using namespace std;

void menyu() {
    cout << "\nМЕНЮ:\n"
         << "1. Добавить трубу\n"
         << "2. Добавить станцию\n"
         << "3. Просмотреть все объекты\n"
         << "4. Редактировать трубу\n"
         << "5. Редактировать станцию\n"
         << "6. Поиск труб\n"
         << "7. Поиск станций\n"
         << "8. Пакетное редактирование труб\n"
         << "9. Удалить объект\n"
         << "10. Сохранить в файл\n"
         << "11. Загрузить из файла\n"
         << "0. Выход\n"
         << "Выберите пункт: ";
}
int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    Upravlenie upravlenie;
    int vybor;
    do {
        menyu();
        vybor = vvod_chisla<int>(0,11);
        switch (vybor) {
        case 1: upravlenie.dobavit_trubu(); break;
        case 2: upravlenie.dobavit_stantsiyu(); break;
        case 3: upravlenie.vyvesti_vse(); break;
        case 4: upravlenie.redaktirovat_trubu(); break;
        case 5: upravlenie.redaktirovat_stantsiyu(); break;
        case 6: { auto ids = upravlenie.poisk_trub(); cout << "Результаты поиска:\n"; upravlenie.vyvesti_truby(ids); break; }
        case 7: { auto ids = upravlenie.poisk_stantsiy(); cout << "Результаты поиска:\n"; upravlenie.vyvesti_stantsii(ids); break; }
        case 8: upravlenie.paketnoe_redaktirovanie_trub(); break;
        case 9: upravlenie.udalit_obekt(); break;
        case 10: upravlenie.sohranit_dannyye(); break;
        case 11: upravlenie.zagruzit_dannyye(); break;
        case 0: cout << "Выход.\n"; break;
        }
    } while (vybor != 0);
    return 0;
}
#include "zhurnal.hpp"
#include <fstream>

using namespace std;

void zapisat_v_zhurnal(const string& sobytie) {
    ofstream fayl_logov("action_log.txt", ios::app);
    if (fayl_logov.is_open()) {
        fayl_logov << "[ЛОГ]: " << sobytie << endl;
        fayl_logov.close();
    }
}
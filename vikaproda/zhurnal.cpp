#include "zhurnal.hpp"
#include <chrono>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {
std::ofstream fayl_logov;

std::string tekushchee_vremya(const char* format) {
    const auto now = std::chrono::system_clock::now();
    const std::time_t time = std::chrono::system_clock::to_time_t(now);
    std::tm local_time{};
#ifdef _WIN32
    localtime_s(&local_time, &time);
#else
    localtime_r(&time, &local_time);
#endif
    std::ostringstream result;
    result << std::put_time(&local_time, format);
    return result.str();
}
}

void inicializirovat_zhurnal() {
    if (fayl_logov.is_open()) {
        return;
    }

    std::error_code error;
    std::filesystem::create_directories("logs", error);
    if (error) {
        std::cerr << "Не удалось создать папку logs: " << error.message() << '\n';
        return;
    }

    const std::string imya_fayla = "logs/log_" + tekushchee_vremya("%d_%m_%Y %H_%M_%S") + ".txt";
    fayl_logov.open(imya_fayla, std::ios::out | std::ios::app);
    if (!fayl_logov.is_open()) {
        std::cerr << "Не удалось открыть файл журнала: " << imya_fayla << '\n';
        return;
    }

    fayl_logov << "[" << tekushchee_vremya("%d.%m.%Y %H:%M:%S") << "] "
               << "Журнал запущен" << std::endl;
}

void zapisat_v_zhurnal(const std::string& sobytie) {
    if (!fayl_logov.is_open()) {
        inicializirovat_zhurnal();
    }

    if (fayl_logov.is_open()) {
        fayl_logov << "[" << tekushchee_vremya("%d.%m.%Y %H:%M:%S") << "] "
                   << sobytie << std::endl;
        fayl_logov.flush();
    }
}

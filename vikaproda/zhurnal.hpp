#ifndef ZHURNAL_HPP
#define ZHURNAL_HPP

#include <string>

// Создаёт отдельный файл журнала для текущего запуска программы.
void inicializirovat_zhurnal();
void zapisat_v_zhurnal(const std::string& sobytie);

#endif

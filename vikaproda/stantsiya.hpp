#ifndef STANTSIYA_HPP
#define STANTSIYA_HPP

#include <string>
#include <vector>

struct Stantsiya {
    int unikalny_id;
    std::string naimenovanie;
    int vsego_tsekhov;
    int rabotayushchikh_tsekhov;
    double koeff_effektivnosti;
};

void dobavit_stantsiyu(std::vector<Stantsiya>& spisok_stantsiy, int& sleduyushchiy_id);
void poisk_stantsiy(const std::vector<Stantsiya>& spisok_stantsiy);

#endif
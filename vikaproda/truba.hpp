#ifndef TRUBA_HPP
#define TRUBA_HPP

#include <string>
#include <vector>

struct Truba {
    int unikalny_id;
    std::string naimenovanie;
    double dlina;
    double diametr;
    bool v_remonte;
};

void dobavit_trubu(std::vector<Truba>& spisok_trub, int& sleduyushchiy_id);
void poisk_trub(const std::vector<Truba>& spisok_trub);
void paketnoe_redaktirovanie_trub(std::vector<Truba>& spisok_trub);

#endif

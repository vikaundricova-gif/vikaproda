#ifndef UPRAVLENIE_HPP
#define UPRAVLENIE_HPP
#include <unordered_map>
#include <unordered_set>
#include "truba.hpp"
#include "stantsiya.hpp"

class Upravlenie {
private:
    std::unordered_map<int, Truba> spisok_trub;
    std::unordered_map<int, Stantsiya> spisok_stantsiy;
public:
    void dobavit_trubu();
    void dobavit_stantsiyu();
    void vyvesti_vse() const;
    void redaktirovat_trubu();
    void redaktirovat_stantsiyu();
    void udalit_obekt();
    std::unordered_set<int> poisk_trub() const;
    std::unordered_set<int> poisk_stantsiy() const;
    void vyvesti_truby(const std::unordered_set<int>& ids) const;
    void vyvesti_stantsii(const std::unordered_set<int>& ids) const;
    void paketnoe_redaktirovanie_trub();
    void sohranit_dannyye() const;
    void zagruzit_dannyye();
};
#endif

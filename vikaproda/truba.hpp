#ifndef TRUBA_HPP
#define TRUBA_HPP
#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>

class GazotransportnayaSet;

class Truba {
private:
    static int sleduyushchiy_id;
    static std::unordered_map<int, Truba> spisok_trub;
    int unikalny_id;
    std::string naimenovanie;
    double dlina;
    double diametr;
    bool v_remonte;
public:
    Truba();
    int getId() const;
    void edit();
    void editRepair(bool value);
    static void dobavit();
    static void vyvesti_vse();
    static void redaktirovat();
    static void udalit();
    static void poisk();
    static void paketnoe_redaktirovanie();
    static void sohranit_dannyye();
    static void zagruzit_dannyye();
    friend std::ostream& operator<<(std::ostream& out, const Truba& t);
    friend std::istream& operator>>(std::istream& in, Truba& t);
    friend std::ofstream& operator<<(std::ofstream& out, const Truba& t);
    friend std::ifstream& operator>>(std::ifstream& in, Truba& t);
    friend class GazotransportnayaSet;
};
#endif

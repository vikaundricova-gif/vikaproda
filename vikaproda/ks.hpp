#ifndef KS_HPP
#define KS_HPP
#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>

class GazotransportnayaSet;

class KS {
private:
    static int sleduyushchiy_id;
    static std::unordered_map<int, KS> spisok_ks;
    int unikalny_id;
    std::string naimenovanie;
    int vsego_tsekhov;
    int rabotayushchikh_tsekhov;
    double koeff_effektivnosti;
public:
    KS();
    int getId() const;
    double protsent_nezadeystvovannykh() const;
    void edit();
    static void dobavit();
    static void vyvesti_vse();
    static void redaktirovat();
    static void udalit();
    static void poisk();
    static void sohranit_dannyye();
    static void zagruzit_dannyye();
    friend std::ostream& operator<<(std::ostream& out, const KS& ks);
    friend std::istream& operator>>(std::istream& in, KS& ks);
    friend std::ofstream& operator<<(std::ofstream& out, const KS& ks);
    friend std::ifstream& operator>>(std::ifstream& in, KS& ks);
    friend class GazotransportnayaSet;
};
#endif

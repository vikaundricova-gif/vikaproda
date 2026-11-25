#ifndef STANTSIYA_HPP
#define STANTSIYA_HPP
#include <iostream>
#include <fstream>
#include <string>

class Stantsiya {
private:
    static int sleduyushchiy_id;
    int unikalny_id;
    std::string naimenovanie;
    int vsego_tsekhov;
    int rabotayushchikh_tsekhov;
    double koeff_effektivnosti;
public:
    Stantsiya();
    int getId() const;
    double protsent_nezadeystvovannykh() const;
    void edit();
    static void sbrosit_id();
    friend std::ostream& operator<<(std::ostream& out, const Stantsiya& s);
    friend std::istream& operator>>(std::istream& in, Stantsiya& s);
    friend std::ofstream& operator<<(std::ofstream& out, const Stantsiya& s);
    friend std::ifstream& operator>>(std::ifstream& in, Stantsiya& s);
    friend bool proverit_stantsiyu_po_nazvaniyu(const Stantsiya& s, const std::string& zapros);
    friend bool proverit_stantsiyu_po_protsentu(const Stantsiya& s, double protsent);
};
#endif

#ifndef GAZOTRANSPORTNAYA_SET_HPP
#define GAZOTRANSPORTNAYA_SET_HPP

#include <vector>
#include <string>

struct Svyaz {
    int ks_vhod;
    int ks_vyhod;
    int nomer_truby;
};

class GazotransportnayaSet {
private:
    std::vector<Svyaz> svyazi;

    bool est_put(int nachalo, int konec) const;

public:
    void soedinit_ks();
    void udalit_ks();
    void otsoedinit_trubu();
    void topologicheskaya_sortirovka() const;
    void maksimalnyy_potok() const;
    void krat_chayshiy_put() const;
    void sohranit_set() const;
    void zagruzit_set();
};

#endif

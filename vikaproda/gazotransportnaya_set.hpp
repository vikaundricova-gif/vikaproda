#ifndef GAZOTRANSPORTNAYA_SET_HPP
#define GAZOTRANSPORTNAYA_SET_HPP

#include <tuple>
#include <vector>

class GazotransportnayaSet {
private:
    // В каждой связи хранятся ID входной КС, выходной КС и трубы.
    std::vector<std::tuple<int, int, int>> soedineniya;

    bool est_put(int nachalo, int konec) const;

public:
    void soedinit_ks();
    void topologicheskaya_sortirovka() const;
};

#endif

#include <iostream>
#include <set>
#include <string>

int main() {
    std::string moi;
    int n = 0;
    if (!(std::cin >> moi >> n)) {
        return 0;
    }

    std::set<std::string> vus;
    int mes_paquets = 0;

    for (int i = 0; i < n; ++i) {
        std::string exp;
        std::cin >> exp;
        if (exp == moi) {
            ++mes_paquets;
            std::cout << exp << " MOI\n";
        } else if (vus.insert(exp).second) {
            std::cout << exp << " DESSINE\n";
        } else {
            std::cout << exp << " DEJA VU\n";
        }
    }

    int participants = static_cast<int>(vus.size());
    std::cout << "PARTICIPANTS " << participants << '\n';
    std::cout << "CUBES " << (participants * 3) << '\n';
    std::cout << "MES PAQUETS " << mes_paquets << '\n';
    return 0;
}

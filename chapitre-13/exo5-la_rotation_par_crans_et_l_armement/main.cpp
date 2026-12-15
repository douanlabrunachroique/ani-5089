#include <cstdlib>
#include <iostream>

int main() {
    long long cran = 0;
    long long seuil = 0;
    int n = 0;
    if (!(std::cin >> cran >> seuil >> n)) {
        return 0;
    }

    bool arme = true;
    long long cumul = 0;
    long long crans = 0;
    long long sansArmement = 0;

    for (int i = 1; i <= n; ++i) {
        long long axe = 0;
        std::cin >> axe;

        long long absAxe = std::llabs(axe);
        long long pivot = 0;

        if (absAxe < seuil) {
            arme = true;
        } else {
            ++sansArmement;
            if (arme) {
                pivot = (axe < 0) ? -cran : cran;
                arme = false;
                ++crans;
            }
        }

        cumul += pivot;
        std::cout << i << ' ' << axe << ' ' << pivot << ' ' << cumul << '\n';
    }

    std::cout << "CRANS " << crans << '\n';
    std::cout << "SANS ARMEMENT " << sansArmement << '\n';

    return 0;
}

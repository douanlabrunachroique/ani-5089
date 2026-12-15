#include <algorithm>
#include <iostream>

int main() {
    long long maxi = 0;
    long long duree = 0;
    long long pas = 0;
    int n = 0;
    if (!(std::cin >> maxi >> duree >> pas >> n)) {
        return 0;
    }

    long long intensite = 0;
    long long pasIntensite = 0;
    if (maxi > 0) {
        pasIntensite = std::max(1LL, maxi * pas / duree);
    }

    long long plein = 0;
    long long pleines = 0;

    for (int i = 1; i <= n; ++i) {
        int deplace = 0;
        std::cin >> deplace;

        if (deplace == 1) {
            intensite = std::min(maxi, intensite + pasIntensite);
        } else {
            intensite = std::max(0LL, intensite - pasIntensite);
        }

        if (intensite == maxi) {
            if (plein == 0) {
                plein = i;
            }
            ++pleines;
        }

        std::cout << i << ' ' << intensite << '\n';
    }

    std::cout << "PLEIN " << plein << '\n';
    std::cout << "PLEINES " << pleines << '\n';

    return 0;
}

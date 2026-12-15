#include <iostream>

int main() {
    long long vitesse = 0;
    long long defaut = 0;
    int n = 0;
    if (!(std::cin >> vitesse >> defaut >> n)) {
        return 0;
    }

    long long bornes = 0;
    long long total = 0;

    for (int i = 0; i < n; ++i) {
        long long pas = 0;
        std::cin >> pas;

        bool refuse = (pas < 0 || pas > 250000);
        long long pasRetenu = refuse ? defaut : pas;
        if (refuse) {
            ++bornes;
        }

        long long distance = vitesse * pasRetenu / 1000000;
        total += distance;

        std::cout << pasRetenu << ' ' << distance << ' ' << (refuse ? "BORNE" : "OK") << '\n';
    }

    std::cout << "BORNES " << bornes << '\n';
    std::cout << "TOTAL " << total << '\n';

    return 0;
}

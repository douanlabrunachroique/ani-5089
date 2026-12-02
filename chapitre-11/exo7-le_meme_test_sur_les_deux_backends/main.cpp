#include <cstdlib>
#include <iostream>
#include <string>

int main() {
    long long tolerance = 0;
    if (!(std::cin >> tolerance)) {
        return 0;
    }

    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    int divergents = 0;
    for (int i = 0; i < n; ++i) {
        std::string nom;
        long long valSim = 0;
        long long valCasque = 0;
        std::cin >> nom >> valSim >> valCasque;

        long long diff = valSim - valCasque;
        long long ecart = (diff < 0) ? -diff : diff;

        std::string verdict;
        if (ecart == 0) {
            verdict = "IDENTIQUE";
        } else if (ecart <= tolerance) {
            verdict = "TOLERE";
        } else {
            verdict = "DIVERGE";
            ++divergents;
        }

        std::cout << nom << ' ' << ecart << ' ' << verdict << '\n';
    }

    int prouve = (n > 0 && divergents == 0) ? 1 : 0;
    std::cout << "DIVERGENTS " << divergents << '\n';
    std::cout << "PROUVE " << prouve << '\n';

    return 0;
}

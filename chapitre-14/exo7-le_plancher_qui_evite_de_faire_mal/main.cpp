#include <iostream>
#include <string>

int main() {
    long long minimale = 0;
    int n = 0;
    if (!(std::cin >> minimale >> n)) {
        return 0;
    }

    int planchers = 0;
    int dangereux = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        long long distance = 0;
        std::cin >> nom >> distance;

        long long retenue = (distance > minimale) ? distance : minimale;
        long long gain_plancher = minimale * 1000 / retenue;

        std::string gain_sans_str;
        if (distance == 0) {
            gain_sans_str = "INFINI";
            ++dangereux;
        } else {
            long long gain_sans = minimale * 1000 / distance;
            gain_sans_str = std::to_string(gain_sans);
            if (gain_sans >= 10000) {
                ++dangereux;
            }
        }

        std::string verdict;
        if (distance < minimale) {
            verdict = "PLANCHER";
            ++planchers;
        } else {
            verdict = "OK";
        }

        std::cout << nom << ' ' << gain_plancher << ' ' << gain_sans_str << ' ' << verdict << '\n';
    }

    std::cout << "PLANCHERS " << planchers << '\n';
    std::cout << "DANGEREUX " << dangereux << '\n';
    return 0;
}

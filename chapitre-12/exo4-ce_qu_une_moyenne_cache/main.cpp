#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    long long budget = 0;
    int n = 0;
    if (!(std::cin >> budget >> n)) {
        return 0;
    }

    if (n <= 0) {
        std::cout << "MOYENNE 0\n";
        std::cout << "MEDIANE 0\n";
        std::cout << "MAXIMUM 0\n";
        std::cout << "DEPASSEMENTS 0\n";
        std::cout << "PIRE SUITE 0\n";
        return 0;
    }

    std::vector<long long> durees(n);
    long long somme = 0;
    long long maximum = 0;
    long long depassements = 0;
    long long suiteCourante = 0;
    long long pireSuite = 0;

    for (int i = 0; i < n; ++i) {
        std::cin >> durees[i];
        somme += durees[i];
        if (i == 0 || durees[i] > maximum) {
            maximum = durees[i];
        }
        if (durees[i] > budget) {
            ++depassements;
            ++suiteCourante;
            if (suiteCourante > pireSuite) {
                pireSuite = suiteCourante;
            }
        } else {
            suiteCourante = 0;
        }
    }

    long long moyenne = somme / n;

    std::vector<long long> triees = durees;
    std::sort(triees.begin(), triees.end());
    long long mediane = 0;
    if (n % 2 == 1) {
        mediane = triees[n / 2];
    } else {
        mediane = (triees[n / 2 - 1] + triees[n / 2]) / 2;
    }

    std::cout << "MOYENNE " << moyenne << '\n';
    std::cout << "MEDIANE " << mediane << '\n';
    std::cout << "MAXIMUM " << maximum << '\n';
    std::cout << "DEPASSEMENTS " << depassements << '\n';
    std::cout << "PIRE SUITE " << pireSuite << '\n';

    return 0;
}

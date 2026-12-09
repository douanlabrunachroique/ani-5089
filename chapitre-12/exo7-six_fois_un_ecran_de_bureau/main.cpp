#include <iostream>
#include <string>

int main() {
    long long refLargeur = 0;
    long long refHauteur = 0;
    long long refYeux = 0;
    long long refHertz = 0;
    if (!(std::cin >> refLargeur >> refHauteur >> refYeux >> refHertz)) {
        return 0;
    }

    long long debitReference = refLargeur * refHauteur * refYeux * refHertz;

    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    long long plusLourds = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        long long largeur = 0;
        long long hauteur = 0;
        long long yeux = 0;
        long long hertz = 0;
        std::cin >> nom >> largeur >> hauteur >> yeux >> hertz;

        long long debit = largeur * hauteur * yeux * hertz;
        long long rapport = (debitReference == 0) ? 0 : (debit * 100 / debitReference);

        if (rapport >= 200) {
            ++plusLourds;
        }

        std::cout << nom << ' ' << debit << ' ' << rapport << '\n';
    }

    std::cout << "REFERENCE " << debitReference << '\n';
    std::cout << "PLUS LOURDS " << plusLourds << '\n';

    return 0;
}

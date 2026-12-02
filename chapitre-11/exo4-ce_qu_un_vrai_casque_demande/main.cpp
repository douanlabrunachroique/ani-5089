#include <iostream>
#include <string>

int main() {
    long long echelle = 0;
    long long budget = 0;
    if (!(std::cin >> echelle >> budget)) {
        return 0;
    }

    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    int tiennent = 0;
    long long economises = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        long long largeur = 0;
        long long hauteur = 0;
        std::cin >> nom >> largeur >> hauteur;

        long long largeurRendue = largeur * echelle / 1000;
        long long hauteurRendue = hauteur * echelle / 1000;
        long long total = largeurRendue * hauteurRendue * 2;
        long long pleinTarif = largeur * hauteur * 2;

        economises += (pleinTarif - total);

        bool tient = (total <= budget);
        if (tient) {
            ++tiennent;
        }

        std::cout << nom << ' ' << largeurRendue << ' ' << hauteurRendue << ' ' << total << ' '
                  << (tient ? "TIENT" : "DEPASSE") << '\n';
    }

    std::cout << "TIENNENT " << tiennent << '\n';
    std::cout << "ECONOMISES " << economises << '\n';

    return 0;
}

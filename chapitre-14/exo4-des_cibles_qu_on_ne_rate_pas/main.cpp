#include <iostream>
#include <string>

int main() {
    long long facteur = 0;
    long long reference = 0;
    int n = 0;
    if (!(std::cin >> facteur >> reference >> n)) {
        return 0;
    }

    long long angle_minimal = facteur * reference;
    int trop_petites = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        long long largeur = 0;
        long long distance = 0;
        std::cin >> nom >> largeur >> distance;

        long long angle = (distance == 0) ? 0 : (largeur * 5700 / distance);
        long long largeur_min = angle_minimal * distance / 5700;
        std::string verdict;
        if (angle >= angle_minimal) {
            verdict = "ASSEZ GRANDE";
        } else {
            verdict = "TROP PETITE";
            ++trop_petites;
        }

        std::cout << nom << ' ' << angle << ' ' << largeur_min << ' ' << verdict << '\n';
    }

    std::cout << "TROP PETITES " << trop_petites << '\n';
    std::cout << "MINIMUM ANGLE " << angle_minimal << '\n';
    return 0;
}

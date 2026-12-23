#include <iostream>
#include <string>

int main() {
    long long densite = 0;
    int n = 0;
    if (!(std::cin >> densite >> n)) {
        return 0;
    }

    int lisibles = 0;
    int illisibles = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        long long hauteur = 0;
        long long distance = 0;
        std::cin >> nom >> hauteur >> distance;

        long long angle = 0;
        long long pixels = 0;
        long long hauteur_min = 0;
        std::string verdict = "ILLISIBLE";

        if (distance != 0) {
            angle = hauteur * 5700 / distance;
            pixels = densite * angle / 100;
            hauteur_min = distance / 57;
            if (pixels >= 20) {
                verdict = "LISIBLE";
                ++lisibles;
            } else if (pixels >= 10) {
                verdict = "PENIBLE";
            } else {
                verdict = "ILLISIBLE";
                ++illisibles;
            }
        } else {
            ++illisibles;
        }

        std::cout << nom << ' ' << angle << ' ' << pixels << ' ' << hauteur_min << ' ' << verdict << '\n';
    }

    std::cout << "LISIBLES " << lisibles << '\n';
    std::cout << "ILLISIBLES " << illisibles << '\n';
    return 0;
}

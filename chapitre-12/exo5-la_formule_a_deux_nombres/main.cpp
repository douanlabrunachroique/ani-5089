#include <iostream>
#include <string>

static long long calculerPixels(long long largeur, long long hauteur, long long echelle) {
    long long l = largeur * echelle / 1000;
    long long h = hauteur * echelle / 1000;
    return l * h;
}

static long long predireTemps(long long fixe, long long pente, long long pixels) {
    return fixe + pente * pixels / 1000000;
}

int main() {
    long long fixe = 0;
    long long pente = 0;
    long long budget = 0;
    if (!(std::cin >> fixe >> pente >> budget)) {
        return 0;
    }

    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    long long tiennent = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        long long largeur = 0;
        long long hauteur = 0;
        long long echelle = 0;
        std::cin >> nom >> largeur >> hauteur >> echelle;

        long long pixels = calculerPixels(largeur, hauteur, echelle);
        long long temps = predireTemps(fixe, pente, pixels);
        bool tient = (temps <= budget);
        if (tient) {
            ++tiennent;
        }

        long long meilleureEchelle = -1;
        for (long long s = 2000; s >= 200; s -= 5) {
            long long p = calculerPixels(largeur, hauteur, s);
            long long t = predireTemps(fixe, pente, p);
            if (t <= budget) {
                meilleureEchelle = s;
                break;
            }
        }

        std::cout << nom << ' ' << pixels << ' ' << temps << ' '
                  << (tient ? "TIENT" : "DEPASSE") << ' ';
        if (meilleureEchelle >= 0) {
            std::cout << meilleureEchelle;
        } else {
            std::cout << "AUCUNE";
        }
        std::cout << '\n';
    }

    std::cout << "TIENNENT " << tiennent << '\n';

    return 0;
}

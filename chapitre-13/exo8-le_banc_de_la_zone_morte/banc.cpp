#include "manche.h"

#include <iomanip>
#include <iostream>

int main() {
    const float zoneMorte = 0.15f;
    const float vitesseMax = 2.5f;
    const float valeurs[] = {0.0f, 0.08f, 0.15f, 0.30f, 0.60f, 1.00f};

    std::cout << std::fixed << std::setprecision(3);
    for (float manche : valeurs) {
        float vSeuillee = VitesseSeuillee(manche, zoneMorte, vitesseMax);
        float vRetiree = VitesseRetiree(manche, zoneMorte, vitesseMax);
        std::cout << manche << '\t' << vSeuillee << '\t' << vRetiree << '\n';
    }

    return 0;
}

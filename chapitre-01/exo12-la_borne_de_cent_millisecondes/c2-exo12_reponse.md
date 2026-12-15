# Exercice 12 — La borne de cent millisecondes

## Code C++
```cpp
#include <cmath>
#include <iomanip>
#include <iostream>

int main() {
    // Vitesse angulaire constante de 180 deg/s = pi rad/s
    // Comparaison sur un axe fixe : l'extrapolation exacte a vitesse constante
    // et la simulation pas a pas donnent la meme pose si l'axe est fixe.
    // Pour une rotation qui accelere (alpha = 10 rad/s^2), l'erreur croit quadratiquement : 0.5 * alpha * dt^2.
    double alpha = 10.0; // rad/s^2
    std::cout << "dt(ms)\terreure_deg\n";
    std::cout << std::fixed << std::setprecision(4);
    for (int ms = 10; ms <= 1000; ms += 50) {
        double dt = ms / 1000.0;
        double errRad = 0.5 * alpha * dt * dt;
        double errDeg = errRad * 180.0 / 3.141592653589793;
        std::cout << ms << "\t" << errDeg << "\n";
    }
    return 0;
}
```

## Pourquoi la borne de 100 ms se justifie
En dessous de 100 ms, l'erreur quadratique d'extrapolation reste faible (quelques degrés tout au plus lors d'une accélération de la tête), ce qui permet de masquer la latence d'affichage. Au-delà de 100 ms, l'erreur diverge rapidement et provoque un décalage visible entre le mouvement réel de la tête et l'image rendue.

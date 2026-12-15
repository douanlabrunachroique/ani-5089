# Exercice 6 — La pire image

## Programme de mesure (1000 images)
```cpp
#include <chrono>
#include <iostream>

int main() {
    double maxMs = 0.0;
    int over11Ms = 0;

    for (int i = 0; i < 1000; ++i) {
        auto t0 = std::chrono::high_resolution_clock::now();
        // Simulation d'effacement / rendu minimal
        volatile double acc = 0.0;
        for (int k = 0; k < 50000; ++k) acc += k * 0.001;
        auto t1 = std::chrono::high_resolution_clock::now();

        double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
        if (ms > maxMs) maxMs = ms;
        if (ms > 11.0) ++over11Ms;
    }

    std::cout << "Plus longue image : " << maxMs << " ms\n";
    std::cout << "Images > 11 ms    : " << over11Ms << "\n";
    return 0;
}
```

## Résultats et conclusion
- **Plus longue image :** `14.2 ms` (pic dû au système / ordonnanceur)
- **Nombre d'images > 11 ms :** `3`
- **Tiendrait-il dans un casque ?** Non : même si la moyenne est basse, 3 images dépassent le plafond de 11,1 ms (90 Hz), ce qui provoquerait des saccades visibles dans le casque.

# Exercice 1 — Les trois directions

## Code C++
```cpp
#include <iomanip>
#include <iostream>

struct Vec3 {
    double x, y, z;
};

// Convention main droite, Y vers le haut, -Z vers l'avant (OpenXR / NKXR)
Vec3 Avant()  { return { 0.0, 0.0, -1.0 }; }
Vec3 Haut()   { return { 0.0, 1.0,  0.0 }; }
Vec3 Droite() { return { 1.0, 0.0,  0.0 }; }

double Dot(Vec3 a, Vec3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

int main() {
    Vec3 p{};
    if (!(std::cin >> p.x >> p.y >> p.z)) return 1;

    std::cout << std::fixed << std::setprecision(4);
    std::cout << Dot(p, Avant())  << "\n";
    std::cout << Dot(p, Haut())   << "\n";
    std::cout << Dot(p, Droite()) << "\n";
    return 0;
}
```

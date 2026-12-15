# Démonstration 3 — Le tour complet à l'envers

## Code C++
```cpp
#include <cmath>
#include <iomanip>
#include <iostream>

struct Vec3 { double x, y, z; };
struct Quat { double w, x, y, z; };

Quat Mul(Quat a, Quat b) {
    return {
        a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z,
        a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
        a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
        a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w
    };
}

Vec3 VitesseAngulaire(Quat q0, Quat q1, double dt, bool cheminCourt) {
    if (cheminCourt) {
        if (q0.w * q1.w + q0.x * q1.x + q0.y * q1.y + q0.z * q1.z < 0.0) {
            q1 = { -q1.w, -q1.x, -q1.y, -q1.z };
        }
    }
    Quat q0Inv = { q0.w, -q0.x, -q0.y, -q0.z };
    Quat dq = Mul(q1, q0Inv);
    double vNorm = std::sqrt(dq.x * dq.x + dq.y * dq.y + dq.z * dq.z);
    if (vNorm < 1e-12) return { 0.0, 0.0, 0.0 };
    double angle = 2.0 * std::atan2(vNorm, dq.w);
    double s = angle / (vNorm * dt);
    return { dq.x * s, dq.y * s, dq.z * s };
}

int main() {
    Quat q0{ 1.0, 0.0, 0.0, 0.0 };
    Quat q1{ -0.9999619, 0.0, -0.0087265, 0.0 }; // delta minuscule (~1 deg) mais signe oppose
    double dt = 0.011; // ~90 Hz

    Vec3 sans = VitesseAngulaire(q0, q1, dt, false);
    Vec3 avec = VitesseAngulaire(q0, q1, dt, true);

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Sans chemin court : (" << sans.x << ", " << sans.y << ", " << sans.z << ") rad/s\n";
    std::cout << "Avec chemin court : (" << avec.x << ", " << avec.y << ", " << avec.z << ") rad/s\n";
    return 0;
}
```

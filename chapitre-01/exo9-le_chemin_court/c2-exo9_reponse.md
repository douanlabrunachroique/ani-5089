# Exercice 9 — Le chemin court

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
        double dot = q0.w * q1.w + q0.x * q1.x + q0.y * q1.y + q0.z * q1.z;
        if (dot < 0.0) q1 = { -q1.w, -q1.x, -q1.y, -q1.z };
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
    Quat q1{ -0.9998477, 0.0, -0.0174524, 0.0 }; // -q1 represente ~2 degres, mais w < 0
    double dt = 0.01;

    Vec3 avec = VitesseAngulaire(q0, q1, dt, true);
    Vec3 sans = VitesseAngulaire(q0, q1, dt, false);

    std::cout << std::fixed << std::setprecision(4);
    std::cout << "Avec chemin court : (" << avec.x << ", " << avec.y << ", " << avec.z << ") rad/s\n";
    std::cout << "Sans chemin court : (" << sans.x << ", " << sans.y << ", " << sans.z << ") rad/s\n";
    return 0;
}
```

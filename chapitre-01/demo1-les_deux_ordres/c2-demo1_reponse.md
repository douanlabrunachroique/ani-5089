# Démonstration 1 — Les deux ordres

## Observation physique
- **Cas 1 (tourner d'un quart de tour à gauche puis avancer de 20 cm) :** l'objet tourne sur place de 90° puis avance de 20 cm selon sa nouvelle direction (vers la gauche).
- **Cas 2 (avancer de 20 cm puis tourner d'un quart de tour à gauche) :** l'objet avance de 20 cm tout droit puis tourne sur place de 90° à gauche.
Les deux positions finales sont différentes.

## Code C++
```cpp
#include <cmath>
#include <iomanip>
#include <iostream>

struct Vec3 { double x, y, z; };
struct Quat { double w, x, y, z; };
struct Pose { Vec3 position; Quat orientation; };

Quat Mul(Quat a, Quat b) {
    return {
        a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z,
        a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
        a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
        a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w
    };
}

Vec3 Rotate(Quat q, Vec3 v) {
    double tx = 2.0 * (q.y * v.z - q.z * v.y);
    double ty = 2.0 * (q.z * v.x - q.x * v.z);
    double tz = 2.0 * (q.x * v.y - q.y * v.x);
    return {
        v.x + q.w * tx + (q.y * tz - q.z * ty),
        v.y + q.w * ty + (q.z * tx - q.x * tz),
        v.z + q.w * tz + (q.x * ty - q.y * tx)
    };
}

Pose Composer(const Pose& a, const Pose& b) {
    Vec3 r = Rotate(a.orientation, b.position);
    return { { a.position.x + r.x, a.position.y + r.y, a.position.z + r.z }, Mul(a.orientation, b.orientation) };
}

int main() {
    double a = 3.141592653589793 / 4.0; // 90 deg / 2
    Pose R{ {0.0, 0.0, 0.0}, {std::cos(a), 0.0, std::sin(a), 0.0} };
    Pose T{ {0.0, 0.0, -0.20}, {1.0, 0.0, 0.0, 0.0} };

    Pose R_puis_T = Composer(R, T);
    Pose T_puis_R = Composer(T, R);

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "R * T (tourner puis avancer) : (" << R_puis_T.position.x << ", " << R_puis_T.position.y << ", " << R_puis_T.position.z << ")\n";
    std::cout << "T * R (avancer puis tourner) : (" << T_puis_R.position.x << ", " << T_puis_R.position.y << ", " << T_puis_R.position.z << ")\n";
    return 0;
}
```

## Réponse
- `T * R` correspond à **avancer de 20 cm puis tourner d'un quart de tour** (la translation `T` est exprimée dans le repère du monde avant la rotation locale `R`).
- `R * T` correspond à **tourner d'un quart de tour puis avancer de 20 cm** (la translation `T` est exprimée dans le repère déjà tourné par `R`).

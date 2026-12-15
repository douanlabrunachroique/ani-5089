# Exercice 3 — L'ordre inverse

## Code C++
```cpp
#include <iomanip>
#include <iostream>

struct Vec3 { double x, y, z; };
struct Quat { double w, x, y, z; };
struct Pose { Vec3 position; Quat orientation; };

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

Vec3 RotationPuisTranslation(const Pose& pose, Vec3 p) {
    Vec3 r = Rotate(pose.orientation, p);
    return { r.x + pose.position.x, r.y + pose.position.y, r.z + pose.position.z };
}

Vec3 TranslationPuisRotation(const Pose& pose, Vec3 p) {
    Vec3 t = { p.x + pose.position.x, p.y + pose.position.y, p.z + pose.position.z };
    return Rotate(pose.orientation, t);
}

int main() {
    Pose pose{ {1.0, 0.0, 0.0}, {0.70710678, 0.0, 0.70710678, 0.0} }; // t=(1,0,0), rot 90 deg Y
    Vec3 p{ 0.0, 0.0, -1.0 };

    Vec3 a = RotationPuisTranslation(pose, p);
    Vec3 b = TranslationPuisRotation(pose, p);

    std::cout << std::fixed << std::setprecision(4);
    std::cout << "R puis T : " << a.x << " " << a.y << " " << a.z << "\n";
    std::cout << "T puis R : " << b.x << " " << b.y << " " << b.z << "\n";
    return 0;
}
```

## Cas où les deux coïncident
- **Pose :** translation `t = (0, 2, 0)` (le long de l'axe Y) et rotation de 90° autour de l'axe Y (`q = (cos(45°), 0, sin(45°), 0)`).
- **Point :** quelconque, par exemple `p = (1, 0, 0)`.
- **Pourquoi :** la rotation autour de Y laisse invariant tout vecteur parallèle à l'axe Y (`R * t = t`), donc `R * (p + t) = R * p + R * t = R * p + t`. Les deux ordres donnent exactement le même point.

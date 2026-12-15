# Exercice 6 — Le bras, en poses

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

Pose Composer(const Pose& parent, const Pose& enfant) {
    Vec3 r = Rotate(parent.orientation, enfant.position);
    return {
        { parent.position.x + r.x, parent.position.y + r.y, parent.position.z + r.z },
        Mul(parent.orientation, enfant.orientation)
    };
}

int main() {
    Pose epaule{ {0.0, 0.0, 0.0}, {1.0, 0.0, 0.0, 0.0} };
    Pose coudeLocal{ {0.30, 0.0, 0.0}, {1.0, 0.0, 0.0, 0.0} };
    Pose mainLocal{ {0.25, 0.0, 0.0}, {1.0, 0.0, 0.0, 0.0} };

    Pose coudeMonde = Composer(epaule, coudeLocal);
    Pose mainMonde = Composer(coudeMonde, mainLocal);

    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Avant rotation : coude=(" << coudeMonde.position.x << ", " << coudeMonde.position.y << ", " << coudeMonde.position.z
              << ") main=(" << mainMonde.position.x << ", " << mainMonde.position.y << ", " << mainMonde.position.z << ")\n";

    // Rotation de l'epaule de 90 degres autour de Y
    epaule.orientation = { std::cos(3.141592653589793 / 4.0), 0.0, std::sin(3.141592653589793 / 4.0), 0.0 };
    coudeMonde = Composer(epaule, coudeLocal);
    mainMonde = Composer(coudeMonde, mainLocal);

    std::cout << "Apres rotation : coude=(" << coudeMonde.position.x << ", " << coudeMonde.position.y << ", " << coudeMonde.position.z
              << ") main=(" << mainMonde.position.x << ", " << mainMonde.position.y << ", " << mainMonde.position.z << ")\n";
    return 0;
}
```

# Exercice 4 — L'inverse d'une pose

## Code C++
```cpp
#include <cmath>
#include <iomanip>
#include <iostream>

struct Vec3 { double x, y, z; };
struct Quat { double w, x, y, z; };
struct Pose { Vec3 position; Quat orientation; };

Quat Conjugue(Quat q) { return { q.w, -q.x, -q.y, -q.z }; }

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

Vec3 AppliquerPose(const Pose& pose, Vec3 p) {
    Vec3 r = Rotate(pose.orientation, p);
    return { r.x + pose.position.x, r.y + pose.position.y, r.z + pose.position.z };
}

Pose Inverser(const Pose& pose) {
    Quat qInv = Conjugue(pose.orientation);
    Vec3 negPos = { -pose.position.x, -pose.position.y, -pose.position.z };
    return { Rotate(qInv, negPos), qInv };
}

int main() {
    Pose pose{ {1.5, -0.4, 2.2}, {0.9238795, 0.0, 0.3826834, 0.0} };
    Vec3 p{ 0.3, 1.2, -0.7 };

    Vec3 p1 = AppliquerPose(pose, p);
    Vec3 p2 = AppliquerPose(Inverser(pose), p1);

    double dx = p2.x - p.x, dy = p2.y - p.y, dz = p2.z - p.z;
    double ecart = std::sqrt(dx * dx + dy * dy + dz * dz);

    std::cout << std::fixed << std::setprecision(8) << "Ecart : " << ecart << "\n";
    return 0;
}
```

# Exercice 5 — La composition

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

Vec3 AppliquerPose(const Pose& pose, Vec3 p) {
    Vec3 r = Rotate(pose.orientation, p);
    return { r.x + pose.position.x, r.y + pose.position.y, r.z + pose.position.z };
}

Pose Composer(const Pose& parent, const Pose& enfant) {
    Vec3 r = Rotate(parent.orientation, enfant.position);
    return {
        { parent.position.x + r.x, parent.position.y + r.y, parent.position.z + r.z },
        Mul(parent.orientation, enfant.orientation)
    };
}

int main() {
    Pose a{ {1.0, 0.5, -1.0}, {0.9238795, 0.0, 0.3826834, 0.0} };
    Pose b{ {0.0, 0.2, -0.5}, {0.9659258, 0.2588190, 0.0, 0.0} };
    Vec3 p{ 0.4, -0.3, 0.8 };

    Vec3 viaCompose = AppliquerPose(Composer(a, b), p);
    Vec3 viaSuccessif = AppliquerPose(a, AppliquerPose(b, p));

    double ecart = std::sqrt(
        (viaCompose.x - viaSuccessif.x) * (viaCompose.x - viaSuccessif.x) +
        (viaCompose.y - viaSuccessif.y) * (viaCompose.y - viaSuccessif.y) +
        (viaCompose.z - viaSuccessif.z) * (viaCompose.z - viaSuccessif.z)
    );

    std::cout << std::fixed << std::setprecision(6);
    std::cout << "Compose   : " << viaCompose.x << " " << viaCompose.y << " " << viaCompose.z << "\n";
    std::cout << "Successif : " << viaSuccessif.x << " " << viaSuccessif.y << " " << viaSuccessif.z << "\n";
    std::cout << "Ecart     : " << ecart << "\n";
    return 0;
}
```

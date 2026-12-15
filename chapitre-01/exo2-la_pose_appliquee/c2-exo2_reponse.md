# Exercice 2 — La pose appliquée

## Code C++
```cpp
#include <iomanip>
#include <iostream>

struct Vec3 {
    double x, y, z;
};

struct Quat {
    double w, x, y, z;
};

struct Pose {
    Vec3 position;
    Quat orientation;
};

Vec3 Rotate(Quat q, Vec3 v) {
    // q * (0, v) * q^-1 (q unitaire)
    double tx = 2.0 * (q.y * v.z - q.z * v.y);
    double ty = 2.0 * (q.z * v.x - q.x * v.z);
    double tz = 2.0 * (q.x * v.y - q.y * v.x);
    return {
        v.x + q.w * tx + (q.y * tz - q.z * ty),
        v.y + q.w * ty + (q.z * tx - q.x * tz),
        v.z + q.w * tz + (q.x * ty - q.y * tx)
    };
}

// Rotation puis translation : R * p + t
Vec3 AppliquerPose(const Pose& pose, Vec3 p) {
    Vec3 r = Rotate(pose.orientation, p);
    return { r.x + pose.position.x, r.y + pose.position.y, r.z + pose.position.z };
}

int main() {
    Pose pose{};
    Vec3 p{};
    if (!(std::cin >> pose.position.x >> pose.position.y >> pose.position.z
                   >> pose.orientation.w >> pose.orientation.x >> pose.orientation.y >> pose.orientation.z
                   >> p.x >> p.y >> p.z)) {
        return 1;
    }

    Vec3 res = AppliquerPose(pose, p);
    std::cout << std::fixed << std::setprecision(4)
              << res.x << " " << res.y << " " << res.z << "\n";
    return 0;
}
```

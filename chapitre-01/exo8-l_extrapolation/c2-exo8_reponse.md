# Exercice 8 — L'extrapolation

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

Pose Extrapoler(const Pose& p, Vec3 vLin, Vec3 vAng, double dt) {
    Vec3 pos = { p.position.x + vLin.x * dt, p.position.y + vLin.y * dt, p.position.z + vLin.z * dt };
    double speed = std::sqrt(vAng.x * vAng.x + vAng.y * vAng.y + vAng.z * vAng.z);
    Quat orient = p.orientation;
    if (speed > 1e-12) {
        double halfAngle = 0.5 * speed * dt;
        double s = std::sin(halfAngle) / speed;
        Quat dq = { std::cos(halfAngle), vAng.x * s, vAng.y * s, vAng.z * s };
        orient = Mul(dq, orient);
    }
    return { pos, orient };
}

int main() {
    Pose p{};
    Vec3 vLin{}, vAng{};
    double dt = 0.0;
    if (!(std::cin >> p.position.x >> p.position.y >> p.position.z
                   >> p.orientation.w >> p.orientation.x >> p.orientation.y >> p.orientation.z
                   >> vLin.x >> vLin.y >> vLin.z
                   >> vAng.x >> vAng.y >> vAng.z
                   >> dt)) {
        return 1;
    }
    Pose res = Extrapoler(p, vLin, vAng, dt);
    std::cout << std::fixed << std::setprecision(4)
              << res.position.x << " " << res.position.y << " " << res.position.z << " "
              << res.orientation.w << " " << res.orientation.x << " " << res.orientation.y << " " << res.orientation.z << "\n";
    return 0;
}
```

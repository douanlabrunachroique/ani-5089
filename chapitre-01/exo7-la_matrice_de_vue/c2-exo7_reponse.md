# Exercice 7 — La matrice de vue

## Code C++
```cpp
#include <cmath>
#include <iomanip>
#include <iostream>

struct Vec3 { double x, y, z; };
struct Quat { double w, x, y, z; };
struct Pose { Vec3 position; Quat orientation; };

struct Mat4 {
    double m[16]; // row-major 4x4
};

Mat4 DepuisPose(const Pose& p) {
    double xx = p.orientation.x * p.orientation.x;
    double yy = p.orientation.y * p.orientation.y;
    double zz = p.orientation.z * p.orientation.z;
    double xy = p.orientation.x * p.orientation.y;
    double xz = p.orientation.x * p.orientation.z;
    double yz = p.orientation.y * p.orientation.z;
    double wx = p.orientation.w * p.orientation.x;
    double wy = p.orientation.w * p.orientation.y;
    double wz = p.orientation.w * p.orientation.z;

    return {{
        1.0 - 2.0 * (yy + zz), 2.0 * (xy - wz),       2.0 * (xz + wy),       p.position.x,
        2.0 * (xy + wz),       1.0 - 2.0 * (xx + zz), 2.0 * (yz - wx),       p.position.y,
        2.0 * (xz - wy),       2.0 * (yz + wx),       1.0 - 2.0 * (xx + yy), p.position.z,
        0.0,                   0.0,                   0.0,                   1.0
    }};
}

// Version directe : inverse d'une pose rigide = (R^T, -R^T * t)
Mat4 VueDirecte(const Pose& p) {
    Quat q = { p.orientation.w, -p.orientation.x, -p.orientation.y, -p.orientation.z };
    double tx = 2.0 * (q.y * (-p.position.z) - q.z * (-p.position.y));
    double ty = 2.0 * (q.z * (-p.position.x) - q.x * (-p.position.z));
    double tz = 2.0 * (q.x * (-p.position.y) - q.y * (-p.position.x));
    Vec3 invT = {
        -p.position.x + q.w * tx + (q.y * tz - q.z * ty),
        -p.position.y + q.w * ty + (q.z * tx - q.x * tz),
        -p.position.z + q.w * tz + (q.x * ty - q.y * tx)
    };
    return DepuisPose({ invT, q });
}

// Inversion generale 4x4 (Gauss-Jordan)
bool InverserGenerale(const Mat4& in, Mat4& out) {
    double a[4][8]{};
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) a[r][c] = in.m[r * 4 + c];
        a[r][4 + r] = 1.0;
    }
    for (int i = 0; i < 4; ++i) {
        int piv = i;
        for (int r = i + 1; r < 4; ++r) {
            if (std::abs(a[r][i]) > std::abs(a[piv][i])) piv = r;
        }
        if (std::abs(a[piv][i]) < 1e-12) return false;
        for (int c = 0; c < 8; ++c) std::swap(a[i][c], a[piv][c]);
        double d = a[i][i];
        for (int c = 0; c < 8; ++c) a[i][c] /= d;
        for (int r = 0; r < 4; ++r) {
            if (r == i) continue;
            double f = a[r][i];
            for (int c = 0; c < 8; ++c) a[r][c] -= f * a[i][c];
        }
    }
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c)
            out.m[r * 4 + c] = a[r][4 + c];
    return true;
}

int main() {
    Pose cam{ {1.2, 1.6, 2.0}, {0.9238795, 0.0, 0.3826834, 0.0} };
    Mat4 invGen{}, invDir = VueDirecte(cam);
    InverserGenerale(DepuisPose(cam), invGen);

    double maxDiff = 0.0;
    for (int i = 0; i < 16; ++i) maxDiff = std::max(maxDiff, std::abs(invGen.m[i] - invDir.m[i]));
    std::cout << "Ecart max (16 coeff) : " << maxDiff << "\n";

    // Pose degeneree : quaternion nul (0, 0, 0, 0)
    Mat4 degen = DepuisPose({ {1.0, 2.0, 3.0}, {0.0, 0.0, 0.0, 0.0} });
    // Note: avec q=(0,0,0,0), la sous-matrice 3x3 est l'identite mais si on passe une matrice degeneree (ligne nulle) :
    degen.m[0] = degen.m[1] = degen.m[2] = 0.0;
    Mat4 outDegen{};
    std::cout << "Inversion matrice degeneree : " << (InverserGenerale(degen, outDegen) ? "reussie" : "echec (non inversible)") << "\n";
    return 0;
}
```

#include "NKMath/NkMat.h"
#include "NKMath/NkAngle.h"
#include "NKRenderer/Core/NkCamera.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

using namespace nkentseu::math;
using namespace nkentseu::renderer;

NkMat4f Projection(float gauche, float droite, float haut, float bas, float nearPlane, float farPlane) {
    const float tanLeft   = std::tan(gauche);
    const float tanRight  = std::tan(droite);
    const float tanUp     = std::tan(haut);
    const float tanDown   = std::tan(bas);
    const float tanWidth  = tanRight - tanLeft;
    const float tanHeight = tanUp - tanDown;

    NkMat4f result; // matrice nulle
    result.mat[0][0] = 2.f / tanWidth;
    result.mat[1][1] = 2.f / tanHeight;
    result.mat[2][0] = (tanRight + tanLeft) / tanWidth;
    result.mat[2][1] = (tanUp + tanDown) / tanHeight;
    result.mat[2][2] = (farPlane + nearPlane) / (nearPlane - farPlane);
    result.mat[2][3] = -1.f;
    result.mat[3][2] = 2.f * farPlane * nearPlane / (nearPlane - farPlane);
    return result;
}

static void Comparer(const char* nom, const NkMat4f& a, const NkMat4f& b) {
    float maxGap = 0.f;
    for (int r = 0; r < 4; ++r) {
        float e[4];
        for (int c = 0; c < 4; ++c) {
            e[c] = std::fabs(a.mat[c][r] - b.mat[c][r]);
            maxGap = std::max(maxGap, e[c]);
        }
        std::printf("%s, row %d : %.7f %.7f %.7f %.7f\n", nom, r, e[0], e[1], e[2], e[3]);
    }
    std::printf("%s : largest gap %.7f\n", nom, maxGap);
}

int main() {
    const float deg2rad = 3.14159265358979323846f / 180.f;
    const float aspect = 1280.f / 720.f;
    const float halfV = 35.f * deg2rad;
    const float halfH = std::atan(std::tan(halfV) * aspect);

    NkMat4f symMain = Projection(-halfH, halfH, halfV, -halfV, 0.05f, 100.f);
    NkMat4f symEng  = NkMat4f::Perspective(NkAngle(70.f), aspect, 0.05f, 100.f);
    Comparer("symmetric", symMain, symEng);

    const float g = -52.f * deg2rad, d = 45.f * deg2rad, h = 48.f * deg2rad, b = -50.f * deg2rad;
    NkMat4f questMain = Projection(g, d, h, b, 0.05f, 100.f);
    NkCamera3D cam;
    cam.SetNearFar(0.05f, 100.f);
    cam.SetFovAsym(g, d, h, b);
    Comparer("quest", questMain, cam.GetProj());
    return 0;
}

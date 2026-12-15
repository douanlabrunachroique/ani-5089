#include "NKMath/NkQuat.h"
#include "NKMath/NkMat.h"
#include "NKMath/NkAngle.h"
#include <cmath>
#include <cstdio>

using namespace nkentseu::math;

int main() {
    const float lacetDeg = 45.f;
    const float tangageDeg = 30.f;

    NkQuatf qLacet   = NkQuatf::RotateY(NkAngle(lacetDeg));
    NkQuatf qTangage = NkQuatf::RotateX(NkAngle(tangageDeg));

    NkVec3f fwd(0.f, 0.f, -1.f);
    NkVec3f g1 = (qLacet * qTangage) * fwd;
    NkVec3f g2 = (qTangage * qLacet) * fwd;

    const NkMat4f rotation = NkMat4f::RotationY(NkAngle(lacetDeg)) * NkMat4f::RotationX(NkAngle(tangageDeg));
    const NkQuatf qMat = NkQuatf(rotation).Normalized();
    NkVec3f g3 = qMat * fwd;

    std::printf("yaw*pitch : (%.4f, %.4f, %.4f)\n", g1.x, g1.y, g1.z);
    std::printf("pitch*yaw : (%.4f, %.4f, %.4f)\n", g2.x, g2.y, g2.z);
    std::printf("matrices  : (%.4f, %.4f, %.4f)\n", g3.x, g3.y, g3.z);

    // Verification a la main : lever les yeux de 30 deg -> y = sin(30 deg) = 0.5000
    float yMain = std::sin(30.f * 3.14159265f / 180.f);
    std::printf("y a la main : %.4f\n", yMain);
    return 0;
}

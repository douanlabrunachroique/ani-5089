#include "NKMath/NkQuat.h"
#include "NKMath/NkMat.h"
#include "NKMath/NkAngle.h"
#include <cstdio>

using namespace nkentseu;
using namespace nkentseu::math;

// Version sans le test if (delta.w < 0.f)
NkVec3f VitesseAngulaire(const NkQuatf& from, const NkQuatf& to, float32 dtSeconds) {
    if (dtSeconds <= 0.f) return NkVec3f(0.f, 0.f, 0.f);
    NkQuatf delta = (to * from.Conjugate()).Normalized();
    const float32 angleRad = delta.Angle().Rad();
    if (angleRad <= 1e-6f) return NkVec3f(0.f, 0.f, 0.f);
    return delta.Axis() * (angleRad / dtSeconds);
}

int main() {
    NkQuatf prev = NkQuatf::Identity();
    const float dt = 1.f / 60.f;
    for (int f = 1; f <= 1080; ++f) {
        float yawDeg = 20.f * f * dt;
        float yawRad = yawDeg * 3.14159265f / 180.f;
        NkQuatf cur = NkQuatf(NkMat4f::RotationY(NkAngle::FromRad(yawRad))).Normalized();
        NkQuatf delta = (cur * prev.Conjugate()).Normalized();
        NkVec3f w = VitesseAngulaire(prev, cur, dt) * (180.f / 3.14159265f);
        if (delta.w < 0.f) {
            std::printf("frame %d : yaw = %.2f deg, speed = (%.2f, %.2f, %.2f) deg/s, delta.w = %.6f\n",
                        f, yawDeg, w.x, w.y, w.z, delta.w);
        }
        prev = cur;
    }
    return 0;
}

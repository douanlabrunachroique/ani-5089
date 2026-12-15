#include "NKMath/NkQuat.h"
#include "NKMath/NkMat.h"
#include "NKMath/NkAngle.h"
#include "NKEvent/NkMouseEvent.h"
#include <cstdio>

using namespace nkentseu;
using namespace nkentseu::math;

NkVec3f VitesseAngulaire(const NkQuatf& from, const NkQuatf& to, float32 dtSeconds) {
    if (dtSeconds <= 0.f) return NkVec3f(0.f, 0.f, 0.f);
    NkQuatf delta = (to * from.Conjugate()).Normalized();
    if (delta.w < 0.f) delta = NkQuatf(-delta.x, -delta.y, -delta.z, -delta.w);
    const float32 angleRad = delta.Angle().Rad();
    if (angleRad <= 1e-6f) return NkVec3f(0.f, 0.f, 0.f);
    return delta.Axis() * (angleRad / dtSeconds);
}

int main() {
    NkQuatf prev = NkQuatf::Identity();
    const float dt = 1.f / 60.f;
    for (int f = 1; f <= 20; ++f) {
        float yawRad = (30.f * f * dt) * 3.14159265f / 180.f;
        NkMat4f rot = NkMat4f::RotationY(NkAngle::FromRad(yawRad)) * NkMat4f::RotationX(NkAngle::FromRad(0.f));
        NkQuatf cur = NkQuatf(rot).Normalized();
        NkVec3f w = VitesseAngulaire(prev, cur, dt) * (180.f / 3.14159265f);
        std::printf("frame %d : dt = %.2f ms, speed = (%.2f, %.2f, %.2f) deg/s\n", f, dt * 1000.f, w.x, w.y, w.z);
        prev = cur;
    }
    return 0;
}

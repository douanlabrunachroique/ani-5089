#include "NKMath/NkQuat.h"
#include "NKMath/NkAngle.h"
#include "NKRenderer/Core/NkCamera.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>

using namespace nkentseu::math;
using namespace nkentseu::renderer;

int main() {
    const float pitchDeg = 30.f;
    const float yaws[5] = { 0.f, 45.f, 90.f, 135.f, 180.f };
    NkQuatf qTangage = NkQuatf::RotateX(NkAngle(pitchDeg));

    for (int order = 0; order < 2; ++order) {
        const char* label = (order == 0) ? "yaw*pitch" : "pitch*yaw";
        for (float y : yaws) {
            NkQuatf qLacet = NkQuatf::RotateY(NkAngle(y));
            NkQuatf q = (order == 0) ? (qLacet * qTangage) : (qTangage * qLacet);
            NkVec3f gaze = q * NkVec3f(0.f, 0.f, -1.f);
            float hDeg = std::asin(gaze.y) * 180.f / 3.14159265f;
            std::printf("%s, yaw %.0f : height %.1f deg\n", label, y, hDeg);
        }
    }

    // Exemple d'utilisation sur la camera :
    // NkCamera3DData cd{};
    // NkQuatf q = ...;
    // cd.target = cd.position + q * NkVec3f(0.f, 0.f, -1.f);
    // cd.up     = q * NkVec3f(0.f, 1.f, 0.f);
    return 0;
}

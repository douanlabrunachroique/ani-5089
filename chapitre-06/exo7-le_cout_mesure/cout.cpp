#include "NKMath/NkQuat.h"
#include "NKMath/NkMat.h"
#include "NKMath/NkAngle.h"
#include "NKTime/NkChrono.h"
#include <cstdio>

using namespace nkentseu;
using namespace nkentseu::math;

int main() {
    const int N = 1000000;
    const float tangageDeg = 30.f;

    // Verification sur un angle
    {
        const float lacetDeg = 45.f;
        const NkMat4f rot = NkMat4f::RotationY(NkAngle(lacetDeg)) * NkMat4f::RotationX(NkAngle(tangageDeg));
        const NkQuatf qMat = NkQuatf(rot).Normalized();
        const NkQuatf qDir = (NkQuatf::RotateY(NkAngle(lacetDeg)) * NkQuatf::RotateX(NkAngle(tangageDeg))).Normalized();
        std::printf("Check 45 deg : mat=(%.4f,%.4f,%.4f,%.4f) quat=(%.4f,%.4f,%.4f,%.4f)\n",
                    qMat.w, qMat.x, qMat.y, qMat.z, qDir.w, qDir.x, qDir.y, qDir.z);
    }

    for (int run = 0; run < 3; ++run) {
        volatile float sum = 0.f;
        NkChrono c;
        for (int i = 0; i < N; ++i) {
            float lacetDeg = (i % 3600) * 0.1f;
            const NkMat4f rotation = NkMat4f::RotationY(NkAngle(lacetDeg)) * NkMat4f::RotationX(NkAngle(tangageDeg));
            const NkQuatf q = NkQuatf(rotation).Normalized();
            sum += q.w + q.x + q.y + q.z;
        }
        std::printf("matrices : %.3f ms (sum=%.1f)\n", c.Elapsed().ToMilliseconds(), sum);
    }

    for (int run = 0; run < 3; ++run) {
        volatile float sum = 0.f;
        NkChrono c;
        for (int i = 0; i < N; ++i) {
            float lacetDeg = (i % 3600) * 0.1f;
            const NkQuatf q = (NkQuatf::RotateY(NkAngle(lacetDeg)) * NkQuatf::RotateX(NkAngle(tangageDeg))).Normalized();
            sum += q.w + q.x + q.y + q.z;
        }
        std::printf("quaternions : %.3f ms (sum=%.1f)\n", c.Elapsed().ToMilliseconds(), sum);
    }
    return 0;
}

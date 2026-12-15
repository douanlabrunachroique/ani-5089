#include "NKTime/NkChrono.h"
#include <cstdio>
#include <cstdlib>

using namespace nkentseu;

int main() {
    double hz = 72.0;
    if (const char* s = std::getenv("MASALLE_HZ")) {
        double v = std::atof(s);
        if (v > 1.0) hz = v;
    }
    const double periodNs = 1e9 / hz;
    const double t0 = (double)NkChrono::Now().nanoseconds;
    double prevPred = 0.0;
    double sumDiff = 0.0;
    int count = 0;

    for (int f = 0; f < 630; ++f) {
        double now = (double)NkChrono::Now().nanoseconds;
        double pred = now + periodNs;
        if (f >= 30) {
            if (f < 50) {
                std::printf("now = %.3f ms, predicted = %.3f ms, gap = %.3f ms\n",
                            (now - t0) * 1e-6, (pred - t0) * 1e-6, (pred - now) * 1e-6);
            }
            if (f > 30) {
                sumDiff += (now - prevPred) * 1e-6;
                ++count;
            }
        }
        prevPred = pred;
    }
    std::printf("hz = %.0f, period = %.3f ms, real - predicted = %.3f ms\n",
                hz, periodNs * 1e-6, count > 0 ? sumDiff / count : 0.0);
    return 0;
}

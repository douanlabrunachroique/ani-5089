#include "NKTime/NkChrono.h"
#include <algorithm>
#include <cstdio>
#include <vector>

using namespace nkentseu;

int main() {
    std::printf("budget 72 Hz : %.3f ms\n", 1000.0 / 72.0);
    std::printf("budget 90 Hz : %.3f ms\n", 1000.0 / 90.0);
    std::printf("budget 120 Hz : %.3f ms\n", 1000.0 / 120.0);

    std::vector<double> dts;
    dts.reserve(1000);
    uint64_t prev = NkChrono::Now().nanoseconds;
    for (int i = 0; i < 1030; ++i) {
        uint64_t now = NkChrono::Now().nanoseconds;
        double dtMs = (double)(now - prev) * 1e-6;
        prev = now;
        if (i >= 30) dts.push_back(dtMs);
    }

    double sum = 0.0, maxMs = 0.0;
    for (double v : dts) { sum += v; if (v > maxMs) maxMs = v; }
    std::sort(dts.begin(), dts.end());
    double avg = sum / dts.size();
    double med = dts[dts.size() / 2];
    std::printf("screen : average %.3f ms, median %.3f ms, max %.3f ms\n", avg, med, maxMs);
    return 0;
}

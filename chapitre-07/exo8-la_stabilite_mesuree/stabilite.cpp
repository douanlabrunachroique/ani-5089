#include "NKTime/NkChrono.h"
#include <cmath>
#include <cstdio>
#include <vector>

using namespace nkentseu;

int main() {
    std::vector<double> dts;
    const double budgetMs = 1000.0 / 90.0;
    uint64_t tStart = NkChrono::Now().nanoseconds;
    uint64_t prev = tStart;
    int frame = 0;

    while (true) {
        uint64_t now = NkChrono::Now().nanoseconds;
        double dtMs = (double)(now - prev) * 1e-6;
        prev = now;
        if (frame >= 30) {
            dts.push_back(dtMs);
            if ((double)(now - tStart) * 1e-9 >= 60.0) break;
        }
        ++frame;
    }

    double sum = 0.0, maxMs = 0.0;
    int over = 0;
    for (double v : dts) {
        sum += v;
        if (v > maxMs) maxMs = v;
        if (v > budgetMs) ++over;
    }
    double avg = sum / dts.size();
    double var = 0.0;
    for (double v : dts) var += (v - avg) * (v - avg);
    double stddev = std::sqrt(var / dts.size());

    std::printf("screen : %zu frames, average %.3f ms, standard deviation %.3f ms, max %.3f ms, over budget %d\n",
                dts.size(), avg, stddev, maxMs, over);
    return 0;
}

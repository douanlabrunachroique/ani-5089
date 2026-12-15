#include "NKRenderer/NkRenderer.h"
#include "NKImage/Core/NkImage.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

using namespace nkentseu;
using namespace nkentseu::renderer;

void RendreDeuxYeux(NkRenderer* rEyeL, NkRenderer* rEyeR, NkOffscreenTarget* cibleG, NkOffscreenTarget* cibleD) {
    rEyeL->SetFinalColorTarget(cibleG);
    rEyeL->SetRenderSizeOverride(640, 720);

    rEyeR->SetFinalColorTarget(cibleD);
    rEyeR->SetRenderSizeOverride(640, 720);

    // A la frame 30 :
    // cibleG->Capture("oeil-gauche.png");
    // cibleD->Capture("oeil-droit.png");
}

void ComparerYeux(const char* fG, const char* fD, const char* fOut, const char* label) {
    NkImage g, d;
    if (!g.Load(fG) || !d.Load(fD)) return;
    NkImage diff = NkImage::Create(640, 720, 4);
    int count = 0, maxGap = 0;
    const int total = 640 * 720;

    for (int y = 0; y < 720; ++y) {
        for (int x = 0; x < 640; ++x) {
            auto pg = g.GetPixel(x, y);
            auto pd = d.GetPixel(x, y);
            int gap = std::max({ std::abs((int)pg.r - (int)pd.r),
                                 std::abs((int)pg.g - (int)pd.g),
                                 std::abs((int)pg.b - (int)pd.b) });
            if (gap > 1) ++count;
            if (gap > maxGap) maxGap = gap;
            int v = std::min(255, gap * 4);
            diff.SetPixel(x, y, v, v, v, 255);
        }
    }
    diff.SavePNG(fOut);
    std::printf("%s : %d pixels out of %d, max gap %d\n", label, count, total, maxGap);
}

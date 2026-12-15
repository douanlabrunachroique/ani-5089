#include "NKImage/Core/NkImage.h"
#include "NKTime/NkChrono.h"
#include <cstdio>

using namespace nkentseu;

static int DiffPixels(const NkImage& a, const NkImage& b) {
    int diff = 0;
    for (int y = 0; y < a.Height(); ++y) {
        for (int x = 0; x < a.Width(); ++x) {
            if (a.GetPixel(x, y) != b.GetPixel(x, y)) ++diff;
        }
    }
    return diff;
}

int main() {
    NkImage orig;
    if (!orig.Load("photo.jpg")) return 1;
    NkImage source = orig.Resize(2048, 2048, NkResizeFilter::NK_BILINEAR);

    const NkResizeFilter filtres[4] = {
        NkResizeFilter::NK_NEAREST,
        NkResizeFilter::NK_BILINEAR,
        NkResizeFilter::NK_BICUBIC,
        NkResizeFilter::NK_LANCZOS3
    };
    const char* noms[4] = { "NK_NEAREST", "NK_BILINEAR", "NK_BICUBIC", "NK_LANCZOS3" };
    const char* fichiers[4] = { "nearest.png", "bilinear.png", "bicubic.png", "lanczos3.png" };

    NkImage res[4];
    double temps[4]{};
    for (int i = 0; i < 4; ++i) {
        NkChrono c;
        for (int k = 0; k < 20; ++k) res[i] = source.Resize(256, 256, filtres[i]);
        temps[i] = c.Elapsed().ToMicroseconds() / 20.0;
        res[i].SavePNG(fichiers[i]);
    }

    for (int i = 0; i < 4; ++i) {
        int d = DiffPixels(res[i], res[1]);
        std::printf("%s : %.0f us, differences : %d\n", noms[i], temps[i], d);
    }
    return 0;
}

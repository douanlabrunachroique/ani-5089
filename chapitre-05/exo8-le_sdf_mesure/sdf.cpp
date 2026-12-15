#include "NKFont/NkFont.h"
#include "NKFont/Embedded/NkFontEmbedded.h"
#include "NKImage/Core/NkImage.h"
#include <algorithm>
#include <cmath>

using namespace nkentseu;

float smoothstep(float a, float b, float x) {
    float t = std::clamp((x - a) / (b - a), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

static float SampleBilinear(const unsigned char* data, int w, int h, float u, float v) {
    float px = u * w - 0.5f, py = v * h - 0.5f;
    int x0 = std::clamp((int)std::floor(px), 0, w - 1), x1 = std::min(x0 + 1, w - 1);
    int y0 = std::clamp((int)std::floor(py), 0, h - 1), y1 = std::min(y0 + 1, h - 1);
    float fx = px - x0, fy = py - y0;
    float a = data[y0 * w + x0] * (1.f - fx) + data[y0 * w + x1] * fx;
    float b = data[y1 * w + x0] * (1.f - fx) + data[y1 * w + x1] * fx;
    return a * (1.f - fy) + b * fy;
}

int main() {
    NkFontAtlas reg32, sdf32, reg128;
    NkFontEmbedded::AddToAtlas(reg32, NkEmbeddedFontId::Inter, 32.f);
    reg32.Build();

    sdf32.sdfMode = true;
    sdf32.sdfSpread = 6;
    NkFontEmbedded::AddToAtlas(sdf32, NkEmbeddedFontId::Inter, 32.f);
    sdf32.Build();

    NkFontEmbedded::AddToAtlas(reg128, NkEmbeddedFontId::Inter, 128.f);
    reg128.Build();

    // Regle du nuanceur kNkFontFragSDF : s = 0.05 donne le bord le plus net sans escalier
    float s = 0.05f;
    float dist = SampleBilinear(sdf32.GetTexDataAsAlpha8(), sdf32.texWidth, sdf32.texHeight, 0.5f, 0.5f) / 255.0f;
    float alpha = smoothstep(0.5f - s, 0.5f + s, dist);
    (void)alpha;
    return 0;
}

#include "NKFont/NkFont.h"
#include "NKFont/Embedded/NkFontEmbedded.h"
#include "NKImage/Core/NkImage.h"
#include "NKRenderer/NkRenderer.h"
#include "NKRenderer/Materials/NkMaterial.h"
#include "NKRenderer/Tools/Render3D/NkRender3D.h"

using namespace nkentseu;
using namespace nkentseu::renderer;

int main() {
    NkFontAtlas atlas;
    NkFont* police = NkFontEmbedded::AddToAtlas(atlas, NkEmbeddedFontId::Inter, 32.f);
    if (!police || !atlas.Build()) return 1;

    const unsigned char* alpha = atlas.GetTexDataAsAlpha8();
    int texW = atlas.texWidth, texH = atlas.texHeight;

    const char* mot = "Sortie";
    float largeurF = 0.f;
    for (const char* p = mot; *p; ++p) {
        if (const NkFontGlyph* g = police->FindGlyph(*p)) largeurF += g->advanceX;
    }
    int imgW = (int)(largeurF + 0.5f);
    int imgH = (int)(police->ascent - police->descent + 0.5f);
    float base = police->ascent;

    NkImage img = NkImage::Create(imgW, imgH, 4, 0x181C24FF);
    float curseur = 0.f;
    for (const char* p = mot; *p; ++p) {
        const NkFontGlyph* g = police->FindGlyph(*p);
        if (!g) continue;
        int xStart = (int)(curseur + g->x0), xEnd = (int)(curseur + g->x1);
        int yStart = (int)(base + g->y0),    yEnd = (int)(base + g->y1);
        for (int y = yStart; y < yEnd; ++y) {
            float fy = (yEnd > yStart) ? (float)(y - yStart) / (yEnd - yStart) : 0.f;
            float v = g->v0 + fy * (g->v1 - g->v0);
            int ay = (int)(v * texH);
            for (int x = xStart; x < xEnd; ++x) {
                float fx = (xEnd > xStart) ? (float)(x - xStart) / (xEnd - xStart) : 0.f;
                float u = g->u0 + fx * (g->u1 - g->u0);
                int ax = (int)(u * texW);
                float cov = alpha[ay * texW + ax] / 255.f;
                img.BlendPixel(x, y, 255, 255, 255, cov);
            }
        }
        curseur += g->advanceX;
    }
    img.SavePNG("panneau.png");
    return 0;
}

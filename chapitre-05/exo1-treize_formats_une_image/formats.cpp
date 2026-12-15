#include "NKImage/Core/NkImage.h"
#include <cstdio>
#include <filesystem>

using namespace nkentseu;

int main() {
    NkImage photo;
    if (!photo.Load("photo.jpg")) {
        std::printf("Erreur chargement photo.jpg\n");
        return 1;
    }

    photo.SavePNG("out.png");
    photo.SaveJPEG("out.jpg", 90);
    photo.SaveBMP("out.bmp");
    photo.SaveTGA("out.tga");
    photo.SaveQOI("out.qoi");

    struct Entry { const char* fmt; const char* file; } entries[5] = {
        { "png", "out.png" },
        { "jpeg", "out.jpg" },
        { "bmp", "out.bmp" },
        { "tga", "out.tga" },
        { "qoi", "out.qoi" }
    };

    for (const auto& e : entries) {
        auto sz = std::filesystem::file_size(e.file);
        NkImage reread;
        if (reread.Load(e.file)) {
            std::printf("%s : %llu octets, %d x %d\n", e.fmt, (unsigned long long)sz, reread.Width(), reread.Height());
        } else {
            std::printf("%s : %llu octets, illisible\n", e.fmt, (unsigned long long)sz);
        }
    }
    return 0;
}

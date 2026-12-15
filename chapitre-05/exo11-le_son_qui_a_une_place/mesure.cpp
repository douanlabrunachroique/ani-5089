#include "NKAudio/NkAudio.h"
#include <cstdio>

using namespace nkentseu::audio;

int main() {
    NkAudioEngine engine;
    NkAudioConfig cfg{};
    cfg.noOutput = true;
    if (!engine.Init(cfg)) return 1;

    float buffer[1024]{};
    engine.RenderToBuffer(buffer, 512);
    std::printf("Mix rendu sans sortie audio\n");

    engine.Shutdown();
    return 0;
}

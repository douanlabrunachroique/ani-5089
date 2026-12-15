#include "NKAudio/NkAudio.h"
#include <cstdio>

using namespace nkentseu::audio;

int main() {
    NkAudioEngine engine;
    NkAudioConfig cfg{};
    cfg.noOutput = true;
    if (!engine.Init(cfg)) return 1;

    float buffer[1024]{};
    const float distances[5] = { 1.f, 2.f, 4.f, 8.f, 16.f };
    for (float d : distances) {
        engine.SetListener({ 0.f, 0.f, d }, { 0.f, 0.f, -1.f }, { 0.f, 1.f, 0.f });
        engine.RenderToBuffer(buffer, 512);
        std::printf("d=%.1f ok\n", d);
    }

    engine.Shutdown();
    return 0;
}

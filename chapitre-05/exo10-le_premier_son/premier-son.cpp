#include "NKAudio/NkAudio.h"
#include <cstdio>
#include <thread>
#include <chrono>

using namespace nkentseu::audio;

int main() {
    NkAudioEngine engine;
    NkAudioConfig cfg{};
    if (!engine.Init(cfg)) return 1;

    NkAudioSample* sample = engine.LoadSample("son.wav");
    if (sample) {
        NkAudioPlayParams p{};
        p.positional = false;
        engine.Play(sample, p);
        std::this_thread::sleep_for(std::chrono::milliseconds(1500));
    }

    engine.Shutdown();
    if (sample) engine.FreeSample(sample);
    return 0;
}

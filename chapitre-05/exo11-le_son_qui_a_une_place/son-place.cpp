#include "NKAudio/NkAudio.h"
#include <thread>
#include <chrono>

using namespace nkentseu::audio;

int main() {
    NkAudioEngine engine;
    NkAudioConfig cfg{};
    if (!engine.Init(cfg)) return 1;

    NkAudioSample* rain = engine.LoadSample("pluie.wav");
    if (rain) {
        NkAudioPlayParams p{};
        p.loop = true;
        p.positional = true;
        p.source3d.position = { -2.0f, 1.4f, -0.9f }; // fenetre gauche
        NkAudioVoiceHandle v = engine.Play(rain, p);

        // Ecouteur suit la camera
        engine.SetListener({ 0.f, 1.7f, 0.f }, { 0.f, 0.f, -1.f }, { 0.f, 1.f, 0.f });
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        engine.Stop(v);
    }

    engine.Shutdown();
    if (rain) engine.FreeSample(rain);
    return 0;
}

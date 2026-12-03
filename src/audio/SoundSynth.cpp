#include "audio/SoundSynth.hpp"

#include "core/Config.hpp"

#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <random>

namespace ark
{
namespace
{
enum class Wave
{
    Sine,
    Square,
    Triangle,
    Noise
};

using Samples = std::vector<std::int16_t>;

// Appends a tone whose pitch slides from startHz to endHz with a decaying envelope.
void addTone(Samples& out, Wave wave, float startHz, float endHz, float seconds, float volume, float decay = 4.f)
{
    std::mt19937                          random(1234u + static_cast<unsigned>(out.size()));
    std::uniform_real_distribution<float> noise(-1.f, 1.f);

    const auto  count  = static_cast<std::size_t>(seconds * SampleRate);
    float       phase  = 0.f;
    float       held   = 0.f;
    const float attack = 0.004f;

    for (std::size_t i = 0; i < count; ++i)
    {
        const float t        = static_cast<float>(i) / static_cast<float>(count);
        const float time     = static_cast<float>(i) / SampleRate;
        const float hz       = startHz + (endHz - startHz) * t;
        const float previous = phase;
        phase                = std::fmod(phase + hz / SampleRate, 1.f);

        float value = 0.f;
        switch (wave)
        {
            case Wave::Sine: value = std::sin(phase * 2.f * config::Pi); break;
            case Wave::Square: value = phase < 0.5f ? 0.6f : -0.6f; break;
            case Wave::Triangle: value = 4.f * std::abs(phase - 0.5f) - 1.f; break;
            case Wave::Noise:
                if (phase < previous)
                    held = noise(random);
                value = held;
                break;
        }

        // Short fade in and out avoids clicks.
        const float envelope = std::min(1.f, time / attack) * std::exp(-decay * t) * std::min(1.f, (1.f - t) * 12.f);
        const float sample   = std::clamp(value * envelope * volume, -1.f, 1.f);
        out.push_back(static_cast<std::int16_t>(sample * 32767.f));
    }
}

void addArpeggio(Samples& out, Wave wave, std::initializer_list<float> notes, float noteSeconds, float volume)
{
    for (const float hz : notes)
        addTone(out, wave, hz, hz, noteSeconds, volume, 2.5f);
}
} // namespace

std::vector<std::int16_t> SoundSynth::generate(SoundId id)
{
    Samples out;
    switch (id)
    {
        case SoundId::Launch: addTone(out, Wave::Triangle, 260.f, 880.f, 0.16f, 0.45f, 2.f); break;
        case SoundId::Wall: addTone(out, Wave::Sine, 330.f, 300.f, 0.07f, 0.35f); break;
        case SoundId::Paddle: addTone(out, Wave::Triangle, 220.f, 440.f, 0.10f, 0.6f, 3.f); break;
        case SoundId::BrickHit: addTone(out, Wave::Square, 520.f, 480.f, 0.07f, 0.25f); break;
        case SoundId::BrickBreak:
            addTone(out, Wave::Noise, 7000.f, 1500.f, 0.04f, 0.3f);
            addTone(out, Wave::Square, 660.f, 990.f, 0.09f, 0.28f);
            break;
        case SoundId::Steel:
            addTone(out, Wave::Sine, 1900.f, 1850.f, 0.03f, 0.35f, 1.f);
            addTone(out, Wave::Triangle, 1250.f, 1230.f, 0.12f, 0.3f, 5.f);
            break;
        case SoundId::LifeLost: addTone(out, Wave::Square, 440.f, 90.f, 0.55f, 0.35f, 2.f); break;
        case SoundId::LevelClear:
            addArpeggio(out, Wave::Triangle, {523.25f, 659.25f, 783.99f, 1046.5f}, 0.11f, 0.5f);
            break;
        case SoundId::Victory:
            addArpeggio(out, Wave::Triangle, {523.25f, 659.25f, 783.99f, 1046.5f, 783.99f, 1046.5f}, 0.13f, 0.5f);
            addTone(out, Wave::Triangle, 1318.5f, 1318.5f, 0.5f, 0.5f, 3.f);
            break;
        case SoundId::GameOver:
            addArpeggio(out, Wave::Square, {392.f, 329.63f, 261.63f}, 0.2f, 0.25f);
            addTone(out, Wave::Square, 196.f, 98.f, 0.6f, 0.25f, 3.f);
            break;
        case SoundId::MenuMove: addTone(out, Wave::Sine, 700.f, 760.f, 0.045f, 0.25f); break;
        case SoundId::MenuSelect: addArpeggio(out, Wave::Triangle, {660.f, 990.f}, 0.06f, 0.4f); break;
        case SoundId::Count: break;
    }
    return out;
}
} // namespace ark

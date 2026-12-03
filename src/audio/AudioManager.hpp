#pragma once

#include "audio/SoundSynth.hpp"

#include <SFML/Audio.hpp>

#include <array>
#include <memory>
#include <vector>

namespace ark
{
class AudioManager
{
public:
    AudioManager();

    void setVolume(int percent);
    void play(SoundId id, float pitch = 1.f);
    void stopAll();

private:
    static constexpr std::size_t SoundCount = static_cast<std::size_t>(SoundId::Count);
    static constexpr std::size_t MaxVoices  = 16;

    // Buffers are declared before voices so that they are destroyed after them.
    std::array<sf::SoundBuffer, SoundCount> m_buffers;
    std::array<bool, SoundCount>            m_loaded{};
    std::vector<std::unique_ptr<sf::Sound>> m_voices;
    std::size_t                             m_nextVoice = 0;
    float                                   m_volume    = 70.f;
};
} // namespace ark

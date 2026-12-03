#include "audio/AudioManager.hpp"

#include <algorithm>

namespace ark
{
AudioManager::AudioManager()
{
    for (std::size_t i = 0; i < SoundCount; ++i)
    {
        const auto samples = SoundSynth::generate(static_cast<SoundId>(i));
        m_loaded[i]        = m_buffers[i].loadFromSamples(samples.data(),
                                                   samples.size(),
                                                   1,
                                                   SampleRate,
                                                          {sf::SoundChannel::Mono});
    }
    m_voices.reserve(MaxVoices);
}

void AudioManager::setVolume(int percent)
{
    m_volume = static_cast<float>(std::clamp(percent, 0, 100));
}

void AudioManager::play(SoundId id, float pitch)
{
    const auto index = static_cast<std::size_t>(id);
    if (index >= SoundCount || !m_loaded[index] || m_volume <= 0.f)
        return;

    sf::Sound* voice = nullptr;
    for (const auto& candidate : m_voices)
    {
        if (candidate->getStatus() == sf::SoundSource::Status::Stopped)
        {
            voice = candidate.get();
            break;
        }
    }

    if (voice == nullptr && m_voices.size() < MaxVoices)
    {
        m_voices.push_back(std::make_unique<sf::Sound>(m_buffers[index]));
        voice = m_voices.back().get();
    }
    else if (voice == nullptr)
    {
        voice       = m_voices[m_nextVoice].get();
        m_nextVoice = (m_nextVoice + 1) % m_voices.size();
    }

    voice->stop();
    voice->setBuffer(m_buffers[index]);
    voice->setPitch(pitch);
    voice->setVolume(m_volume);
    voice->play();
}

void AudioManager::stopAll()
{
    for (const auto& voice : m_voices)
        voice->stop();
}
} // namespace ark

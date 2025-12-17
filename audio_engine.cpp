#include "audio_engine.h"
#include "track.h"
#include <cmath>
#include <algorithm>

namespace PianoEditor {

AudioEngine::AudioEngine() {
}

AudioEngine::~AudioEngine() {
}

void AudioEngine::play() {
    is_playing_ = true;
}

void AudioEngine::pause() {
    is_playing_ = false;
}

void AudioEngine::stop() {
    is_playing_ = false;
    current_time_ = 0;
}

void AudioEngine::setTempo(uint32_t bpm) {
    tempo_ = std::max(1u, bpm);
}

void AudioEngine::addTrack(std::shared_ptr<Track> track) {
    tracks_.push_back(track);
}

void AudioEngine::removeTrack(size_t index) {
    if (index < tracks_.size()) {
        tracks_.erase(tracks_.begin() + index);
    }
}

void AudioEngine::generateAudioBuffer(float* buffer, uint32_t frames) {
    if (!is_playing_) {
        std::fill(buffer, buffer + frames, 0.0f);
        return;
    }
    
    std::fill(buffer, buffer + frames, 0.0f);
    
    // Mix all tracks
    for (const auto& track : tracks_) {
        if (track->isMuted()) continue;
        
        std::vector<float> track_buffer(frames, 0.0f);
        
        // Generate notes for this track
        for (const auto& note : track->getNotes()) {
            uint32_t note_start = note.getStartTime() * sample_rate_ / 1000;
            uint32_t note_end = note.getEndTime() * sample_rate_ / 1000;
            
            for (uint32_t i = 0; i < frames; ++i) {
                uint32_t sample_pos = current_time_ + i;
                
                if (sample_pos >= note_start && sample_pos < note_end) {
                    uint32_t time_in_note = sample_pos - note_start;
                    float sample = generateSineWave(
                        440.0f * std::pow(2.0f, (note.getPitch() - 69) / 12.0f),
                        time_in_note,
                        sample_rate_
                    );
                    
                    // Apply velocity and envelope
                    float envelope = 1.0f;
                    uint32_t note_duration = note_end - note_start;
                    if (time_in_note < note_duration / 10) {
                        // Attack
                        envelope = static_cast<float>(time_in_note) / (note_duration / 10);
                    } else if (time_in_note > note_duration * 9 / 10) {
                        // Release
                        envelope = 1.0f - static_cast<float>(time_in_note - note_duration * 9 / 10) / (note_duration / 10);
                    }
                    
                    track_buffer[i] += sample * (note.getVelocity() / 127.0f) * envelope;
                }
            }
        }
        
        // Mix track into main buffer
        float track_volume = track->getVolume();
        for (uint32_t i = 0; i < frames; ++i) {
            buffer[i] += track_buffer[i] * track_volume;
        }
    }
    
    // Apply master volume and clipping
    for (uint32_t i = 0; i < frames; ++i) {
        buffer[i] *= master_volume_;
        buffer[i] = std::clamp(buffer[i], -1.0f, 1.0f);
    }
    
    current_time_ += frames;
}

float AudioEngine::generateSineWave(float frequency, uint32_t sample, uint32_t sample_rate) {
    float phase = 2.0f * 3.14159265359f * frequency * sample / sample_rate;
    return std::sin(phase);
}

} // namespace PianoEditor

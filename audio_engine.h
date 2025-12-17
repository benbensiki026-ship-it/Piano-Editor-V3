#pragma once

#include <vector>
#include <memory>
#include <queue>
#include <atomic>

namespace PianoEditor {

class Track;
class Note;

/**
 * @class AudioEngine
 * @brief Manages audio playback, synthesis, and mixing
 */
class AudioEngine {
public:
    AudioEngine();
    ~AudioEngine();
    
    // Playback control
    void play();
    void pause();
    void stop();
    void setTempo(uint32_t bpm);
    
    // Audio configuration
    void setSampleRate(uint32_t sample_rate) { sample_rate_ = sample_rate; }
    void setBufferSize(uint32_t buffer_size) { buffer_size_ = buffer_size; }
    
    // Track management
    void addTrack(std::shared_ptr<Track> track);
    void removeTrack(size_t index);
    
    // Getters
    [[nodiscard]] bool isPlaying() const { return is_playing_; }
    [[nodiscard]] uint32_t getTempo() const { return tempo_; }
    [[nodiscard]] uint32_t getCurrentTime() const { return current_time_; }
    [[nodiscard]] uint32_t getSampleRate() const { return sample_rate_; }
    
    // Audio generation
    void generateAudioBuffer(float* buffer, uint32_t frames);
    
    // Effects
    void setMasterVolume(float volume) { master_volume_ = std::clamp(volume, 0.0f, 1.0f); }
    void setReverb(float amount) { reverb_amount_ = std::clamp(amount, 0.0f, 1.0f); }
    
private:
    std::vector<std::shared_ptr<Track>> tracks_;
    
    std::atomic<bool> is_playing_{false};
    uint32_t tempo_ = 120;
    uint32_t current_time_ = 0;
    uint32_t sample_rate_ = 44100;
    uint32_t buffer_size_ = 4096;
    float master_volume_ = 1.0f;
    float reverb_amount_ = 0.0f;
    
    // Synthesis helpers
    [[nodiscard]] float synthesizeWave(uint8_t pitch, uint32_t time_in_sample) const;
    [[nodiscard]] static float generateSineWave(float frequency, uint32_t sample, uint32_t sample_rate);
};

} // namespace PianoEditor

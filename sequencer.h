#pragma once

#include <cstdint>
#include <chrono>
#include <vector>

namespace PianoEditor {

class Track;

/**
 * @class Sequencer
 * @brief Manages timing and sequencing of notes
 */
class Sequencer {
public:
    explicit Sequencer(uint32_t sample_rate = 44100);
    
    // Playback control
    void start();
    void pause();
    void stop();
    void seek(uint32_t time_ms);
    
    // Configuration
    void setTempo(uint32_t bpm);
    void setTimeSignature(uint8_t numerator, uint8_t denominator);
    void setQuantization(uint8_t steps); // 0 = off, 4, 8, 16, 32 steps per beat
    
    // Getters
    [[nodiscard]] bool isPlaying() const { return is_playing_; }
    [[nodiscard]] bool isPaused() const { return is_paused_; }
    [[nodiscard]] uint32_t getTempo() const { return tempo_; }
    [[nodiscard]] uint32_t getCurrentTime() const { return current_time_; }
    [[nodiscard]] uint32_t getPosition() const { return position_; }
    [[nodiscard]] uint32_t getSampleRate() const { return sample_rate_; }
    
    // Timing utilities
    [[nodiscard]] uint32_t beatToSamples(float beats) const;
    [[nodiscard]] float samplesToBeats(uint32_t samples) const;
    [[nodiscard]] uint32_t beatToMilliseconds(float beats) const;
    [[nodiscard]] float millisecondsToBeats(uint32_t ms) const;
    
    // Update (called regularly)
    void update(uint32_t delta_ms);
    
private:
    uint32_t sample_rate_;
    uint32_t tempo_ = 120; // BPM
    uint8_t time_sig_numerator_ = 4;
    uint8_t time_sig_denominator_ = 4;
    uint8_t quantization_ = 0;
    
    bool is_playing_ = false;
    bool is_paused_ = false;
    uint32_t current_time_ = 0; // ms
    uint32_t position_ = 0;     // samples
    
    std::chrono::steady_clock::time_point start_time_;
};

} // namespace PianoEditor

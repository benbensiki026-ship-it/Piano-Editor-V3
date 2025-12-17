#include "sequencer.h"
#include <cmath>

namespace PianoEditor {

Sequencer::Sequencer(uint32_t sample_rate)
    : sample_rate_(sample_rate) {
}

void Sequencer::start() {
    is_playing_ = true;
    is_paused_ = false;
    start_time_ = std::chrono::steady_clock::now();
}

void Sequencer::pause() {
    is_paused_ = true;
}

void Sequencer::stop() {
    is_playing_ = false;
    is_paused_ = false;
    current_time_ = 0;
    position_ = 0;
}

void Sequencer::seek(uint32_t time_ms) {
    current_time_ = time_ms;
    position_ = beatToSamples(millisecondsToBeats(time_ms));
}

void Sequencer::setTempo(uint32_t bpm) {
    tempo_ = std::max(1u, bpm);
}

void Sequencer::setTimeSignature(uint8_t numerator, uint8_t denominator) {
    time_sig_numerator_ = numerator;
    time_sig_denominator_ = denominator;
}

void Sequencer::setQuantization(uint8_t steps) {
    quantization_ = steps;
}

uint32_t Sequencer::beatToSamples(float beats) const {
    return (uint32_t)(beats * sample_rate_ * 60.0f / tempo_ / 4.0f);
}

float Sequencer::samplesToBeats(uint32_t samples) const {
    return samples * tempo_ / (sample_rate_ * 60.0f / 4.0f);
}

uint32_t Sequencer::beatToMilliseconds(float beats) const {
    return (uint32_t)(beats * 60000.0f / tempo_ / 4.0f);
}

float Sequencer::millisecondsToBeats(uint32_t ms) const {
    return ms * tempo_ / 60000.0f / 4.0f;
}

void Sequencer::update(uint32_t delta_ms) {
    if (!is_playing_ || is_paused_) return;
    
    current_time_ += delta_ms;
    position_ = beatToSamples(millisecondsToBeats(current_time_));
}

} // namespace PianoEditor

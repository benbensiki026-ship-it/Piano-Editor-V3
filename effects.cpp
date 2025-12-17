#include "effects.h"
#include <cmath>
#include <algorithm>

namespace PianoEditor {

// ReverbEffect Implementation
ReverbEffect::ReverbEffect(uint32_t sample_rate)
    : sample_rate_(sample_rate), buffer_(MAX_DELAY, 0.0f) {
}

void ReverbEffect::process(float* buffer, uint32_t frames) {
    for (uint32_t i = 0; i < frames; ++i) {
        // Simplified reverb using a delay buffer
        float delayed = buffer_[write_pos_];
        buffer[i] = buffer[i] * (1.0f - wet_amount_) + delayed * wet_amount_;
        
        buffer_[write_pos_] = buffer[i];
        write_pos_ = (write_pos_ + 1) % MAX_DELAY;
    }
}

void ReverbEffect::setParameter(int param, float value) {
    if (param == 0) {
        wet_amount_ = std::clamp(value, 0.0f, 1.0f);
    }
}

// DelayEffect Implementation
DelayEffect::DelayEffect(uint32_t sample_rate)
    : sample_rate_(sample_rate), buffer_(MAX_DELAY, 0.0f) {
}

void DelayEffect::process(float* buffer, uint32_t frames) {
    for (uint32_t i = 0; i < frames; ++i) {
        size_t read_pos = (write_pos_ + MAX_DELAY - delay_samples_) % MAX_DELAY;
        float delayed = buffer_[read_pos];
        
        float output = buffer[i] * (1.0f - mix_) + delayed * mix_;
        buffer_[write_pos_] = output + delayed * feedback_;
        buffer[i] = output;
        
        write_pos_ = (write_pos_ + 1) % MAX_DELAY;
    }
}

void DelayEffect::setParameter(int param, float value) {
    if (param == 0) {
        setDelayTime(value);
    } else if (param == 1) {
        setFeedback(value);
    } else if (param == 2) {
        mix_ = std::clamp(value, 0.0f, 1.0f);
    }
}

void DelayEffect::setDelayTime(float ms) {
    delay_samples_ = (uint32_t)(sample_rate_ * ms / 1000.0f);
    delay_samples_ = std::min(delay_samples_, (uint32_t)MAX_DELAY);
}

// EqualizerEffect Implementation
EqualizerEffect::EqualizerEffect() {
}

void EqualizerEffect::process(float* buffer, uint32_t frames) {
    // Simplified EQ - in a real implementation, use proper biquad filters
    for (uint32_t i = 0; i < frames; ++i) {
        float gain = std::pow(10.0f, (low_gain_ + mid_gain_ + high_gain_) / 3.0f / 20.0f);
        buffer[i] *= gain;
        buffer[i] = std::clamp(buffer[i], -1.0f, 1.0f);
    }
}

void EqualizerEffect::setParameter(int param, float value) {
    if (param == 0) {
        low_gain_ = value;
    } else if (param == 1) {
        mid_gain_ = value;
    } else if (param == 2) {
        high_gain_ = value;
    }
}

float EqualizerEffect::getParameter(int param) const {
    if (param == 0) return low_gain_;
    if (param == 1) return mid_gain_;
    if (param == 2) return high_gain_;
    return 0.0f;
}

// EffectChain Implementation
void EffectChain::addEffect(std::unique_ptr<Effect> effect) {
    effects_.push_back(std::move(effect));
}

void EffectChain::removeEffect(size_t index) {
    if (index < effects_.size()) {
        effects_.erase(effects_.begin() + index);
    }
}

void EffectChain::process(float* buffer, uint32_t frames) {
    for (auto& effect : effects_) {
        effect->process(buffer, frames);
    }
}

} // namespace PianoEditor

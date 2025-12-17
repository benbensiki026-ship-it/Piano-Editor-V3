#pragma once

#include <vector>
#include <memory>
#include <cstring>

namespace PianoEditor {

/**
 * @class Effect
 * @brief Base class for audio effects
 */
class Effect {
public:
    virtual ~Effect() = default;
    
    virtual void process(float* buffer, uint32_t frames) = 0;
    virtual void setParameter(int param, float value) = 0;
    virtual [[nodiscard]] float getParameter(int param) const = 0;
};

/**
 * @class ReverbEffect
 * @brief Convolution reverb effect
 */
class ReverbEffect : public Effect {
public:
    ReverbEffect(uint32_t sample_rate);
    
    void process(float* buffer, uint32_t frames) override;
    void setParameter(int param, float value) override;
    [[nodiscard]] float getParameter(int param) const override { return wet_amount_; }
    
private:
    uint32_t sample_rate_;
    float wet_amount_ = 0.3f;
    std::vector<float> buffer_;
    size_t write_pos_ = 0;
    static constexpr size_t MAX_DELAY = 48000; // 1 second at 48kHz
};

/**
 * @class DelayEffect
 * @brief Echo/delay effect
 */
class DelayEffect : public Effect {
public:
    DelayEffect(uint32_t sample_rate);
    
    void process(float* buffer, uint32_t frames) override;
    void setParameter(int param, float value) override;
    [[nodiscard]] float getParameter(int param) const override { return feedback_; }
    
    // Parameters: 0 = delay time (ms), 1 = feedback, 2 = wet/dry mix
    void setDelayTime(float ms);
    void setFeedback(float fb) { feedback_ = std::clamp(fb, 0.0f, 0.95f); }
    
private:
    uint32_t sample_rate_;
    std::vector<float> buffer_;
    size_t write_pos_ = 0;
    size_t delay_samples_ = 22050; // 500ms default
    float feedback_ = 0.5f;
    float mix_ = 0.3f;
    static constexpr size_t MAX_DELAY = 96000; // 2 seconds at 48kHz
};

/**
 * @class EqualizerEffect
 * @brief 3-band parametric equalizer
 */
class EqualizerEffect : public Effect {
public:
    EqualizerEffect();
    
    void process(float* buffer, uint32_t frames) override;
    void setParameter(int param, float value) override;
    [[nodiscard]] float getParameter(int param) const override;
    
    // Parameters: 0 = low, 1 = mid, 2 = high (dB values)
    void setLowGain(float db) { low_gain_ = db; }
    void setMidGain(float db) { mid_gain_ = db; }
    void setHighGain(float db) { high_gain_ = db; }
    
private:
    float low_gain_ = 0.0f;
    float mid_gain_ = 0.0f;
    float high_gain_ = 0.0f;
};

/**
 * @class EffectChain
 * @brief Manages a chain of effects
 */
class EffectChain {
public:
    void addEffect(std::unique_ptr<Effect> effect);
    void removeEffect(size_t index);
    void process(float* buffer, uint32_t frames);
    [[nodiscard]] size_t getEffectCount() const { return effects_.size(); }
    
private:
    std::vector<std::unique_ptr<Effect>> effects_;
};

} // namespace PianoEditor

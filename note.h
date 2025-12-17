#pragma once

#include <cstdint>
#include <string>
#include <chrono>

namespace PianoEditor {

/**
 * @class Note
 * @brief Represents a single musical note with pitch, duration, and velocity
 */
class Note {
public:
    enum class NoteType {
        WHOLE = 4,
        HALF = 2,
        QUARTER = 1,
        EIGHTH = 0.5,
        SIXTEENTH = 0.25,
        THIRTY_SECOND = 0.125
    };

    // Constructors
    Note() = default;
    Note(uint8_t pitch, uint32_t start_time, uint32_t duration, uint8_t velocity);

    // Getters
    [[nodiscard]] uint8_t getPitch() const { return pitch_; }
    [[nodiscard]] uint32_t getStartTime() const { return start_time_; }
    [[nodiscard]] uint32_t getDuration() const { return duration_; }
    [[nodiscard]] uint8_t getVelocity() const { return velocity_; }
    [[nodiscard]] uint8_t getChannel() const { return channel_; }
    [[nodiscard]] bool isSelected() const { return is_selected_; }

    // Setters
    void setPitch(uint8_t pitch) { pitch_ = pitch; }
    void setStartTime(uint32_t time) { start_time_ = time; }
    void setDuration(uint32_t duration) { duration_ = duration; }
    void setVelocity(uint8_t velocity) { velocity_ = velocity; }
    void setChannel(uint8_t channel) { channel_ = channel; }
    void setSelected(bool selected) { is_selected_ = selected; }

    // Utility functions
    [[nodiscard]] uint32_t getEndTime() const { return start_time_ + duration_; }
    [[nodiscard]] std::string getPitchName() const;
    [[nodiscard]] static std::string pitchToName(uint8_t pitch);

    // Operators
    bool operator<(const Note& other) const {
        return start_time_ < other.start_time_;
    }

private:
    uint8_t pitch_ = 60;           // MIDI note number (60 = Middle C)
    uint32_t start_time_ = 0;      // Start time in milliseconds
    uint32_t duration_ = 500;      // Duration in milliseconds
    uint8_t velocity_ = 100;       // Velocity (0-127)
    uint8_t channel_ = 0;          // MIDI channel
    bool is_selected_ = false;     // Selection state for editing
};

} // namespace PianoEditor

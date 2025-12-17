#include "note.h"
#include <array>
#include <stdexcept>

namespace PianoEditor {

constexpr std::array<const char*, 12> NOTE_NAMES = {
    "C", "C#", "D", "D#", "E", "F",
    "F#", "G", "G#", "A", "A#", "B"
};

Note::Note(uint8_t pitch, uint32_t start_time, uint32_t duration, uint8_t velocity)
    : pitch_(pitch), start_time_(start_time), duration_(duration), velocity_(velocity) {
}

std::string Note::getPitchName() const {
    return pitchToName(pitch_);
}

std::string Note::pitchToName(uint8_t pitch) {
    if (pitch > 127) {
        throw std::out_of_range("MIDI pitch out of range");
    }
    
    const uint8_t note_in_octave = pitch % 12;
    const uint8_t octave = pitch / 12 - 1;
    
    std::string name = NOTE_NAMES[note_in_octave];
    name += std::to_string(octave);
    return name;
}

} // namespace PianoEditor

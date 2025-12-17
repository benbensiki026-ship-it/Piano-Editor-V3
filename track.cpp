#include "track.h"
#include <algorithm>

namespace PianoEditor {

Track::Track(const std::string& name) : name_(name) {
}

void Track::addNote(const Note& note) {
    notes_.push_back(note);
}

void Track::removeNote(size_t index) {
    if (index < notes_.size()) {
        notes_.erase(notes_.begin() + index);
    }
}

void Track::clearNotes() {
    notes_.clear();
}

void Track::sortNotes() {
    std::sort(notes_.begin(), notes_.end());
}

void Track::deleteSelectedNotes() {
    notes_.erase(
        std::remove_if(notes_.begin(), notes_.end(),
                      [](const Note& n) { return n.isSelected(); }),
        notes_.end()
    );
}

void Track::selectNotesInRange(uint32_t start_time, uint32_t end_time) {
    for (auto& note : notes_) {
        if (note.getStartTime() >= start_time && note.getEndTime() <= end_time) {
            note.setSelected(true);
        }
    }
}

void Track::clearSelection() {
    for (auto& note : notes_) {
        note.setSelected(false);
    }
}

void Track::transposeSelectedNotes(int8_t semitones) {
    for (auto& note : notes_) {
        if (note.isSelected()) {
            int new_pitch = static_cast<int>(note.getPitch()) + semitones;
            new_pitch = std::clamp(new_pitch, 0, 127);
            note.setPitch(static_cast<uint8_t>(new_pitch));
        }
    }
}

void Track::scaleVelocitySelectedNotes(float scale) {
    for (auto& note : notes_) {
        if (note.isSelected()) {
            int new_velocity = static_cast<int>(note.getVelocity() * scale);
            new_velocity = std::clamp(new_velocity, 0, 127);
            note.setVelocity(static_cast<uint8_t>(new_velocity));
        }
    }
}

uint32_t Track::getDuration() const {
    if (notes_.empty()) return 0;
    
    uint32_t max_end = 0;
    for (const auto& note : notes_) {
        max_end = std::max(max_end, note.getEndTime());
    }
    return max_end;
}

Note* Track::findNote(uint32_t time) {
    for (auto& note : notes_) {
        if (note.getStartTime() == time) {
            return &note;
        }
    }
    return nullptr;
}

} // namespace PianoEditor

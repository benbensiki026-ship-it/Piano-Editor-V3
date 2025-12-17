#pragma once

#include "note.h"
#include <vector>
#include <string>
#include <memory>

namespace PianoEditor {

/**
 * @class Track
 * @brief Manages a collection of notes and track properties
 */
class Track {
public:
    explicit Track(const std::string& name = "Track 1");
    
    // Note management
    void addNote(const Note& note);
    void removeNote(size_t index);
    void clearNotes();
    void sortNotes();
    
    // Getters
    [[nodiscard]] const std::vector<Note>& getNotes() const { return notes_; }
    [[nodiscard]] std::vector<Note>& getNotes() { return notes_; }
    [[nodiscard]] const std::string& getName() const { return name_; }
    [[nodiscard]] uint8_t getChannel() const { return channel_; }
    [[nodiscard]] uint8_t getInstrument() const { return instrument_; }
    [[nodiscard]] float getVolume() const { return volume_; }
    [[nodiscard]] bool isMuted() const { return is_muted_; }
    [[nodiscard]] bool isSolo() const { return is_solo_; }
    [[nodiscard]] size_t getNoteCount() const { return notes_.size(); }
    
    // Setters
    void setName(const std::string& name) { name_ = name; }
    void setChannel(uint8_t channel) { channel_ = channel; }
    void setInstrument(uint8_t instrument) { instrument_ = instrument; }
    void setVolume(float volume) { volume_ = std::clamp(volume, 0.0f, 1.0f); }
    void setMuted(bool muted) { is_muted_ = muted; }
    void setSolo(bool solo) { is_solo_ = solo; }
    
    // Editing operations
    void deleteSelectedNotes();
    void selectNotesInRange(uint32_t start_time, uint32_t end_time);
    void clearSelection();
    void transposeSelectedNotes(int8_t semitones);
    void scaleVelocitySelectedNotes(float scale);
    
    // Utility
    [[nodiscard]] uint32_t getDuration() const;
    [[nodiscard]] Note* findNote(uint32_t time);
    
private:
    std::vector<Note> notes_;
    std::string name_;
    uint8_t channel_ = 0;
    uint8_t instrument_ = 0;
    float volume_ = 1.0f;
    bool is_muted_ = false;
    bool is_solo_ = false;
};

} // namespace PianoEditor

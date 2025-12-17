#pragma once

#include <string>
#include <vector>
#include <memory>

namespace PianoEditor {

class Track;
class Note;

/**
 * @class FileHandler
 * @brief Manages file I/O operations (MIDI, JSON, etc.)
 */
class FileHandler {
public:
    // File formats
    enum class FileFormat {
        MIDI,
        JSON,
        WAV
    };
    
    // Load operations
    static bool loadMIDI(const std::string& filepath, std::vector<std::shared_ptr<Track>>& tracks);
    static bool loadJSON(const std::string& filepath, std::vector<std::shared_ptr<Track>>& tracks);
    
    // Save operations
    static bool saveMIDI(const std::string& filepath, const std::vector<std::shared_ptr<Track>>& tracks);
    static bool saveJSON(const std::string& filepath, const std::vector<std::shared_ptr<Track>>& tracks);
    static bool saveWAV(const std::string& filepath, const std::vector<float>& audio_data, uint32_t sample_rate);
    
    // Utility
    static FileFormat detectFormat(const std::string& filepath);
    static bool fileExists(const std::string& filepath);
    
private:
    // MIDI helpers
    static uint32_t readVariableLength(std::ifstream& file);
    static void writeVariableLength(std::ofstream& file, uint32_t value);
    static uint8_t pitchFromName(const std::string& name);
    
    // JSON helpers
    static std::string trackToJSON(const Track& track);
    static void trackFromJSON(const std::string& json, Track& track);
};

} // namespace PianoEditor

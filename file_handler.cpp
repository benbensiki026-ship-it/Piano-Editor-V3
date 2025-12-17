#include "file_handler.h"
#include "track.h"
#include <fstream>
#include <sstream>
#include <filesystem>

namespace fs = std::filesystem;

namespace PianoEditor {

bool FileHandler::loadMIDI(const std::string& filepath, std::vector<std::shared_ptr<Track>>& tracks) {
    if (!fileExists(filepath)) return false;
    
    std::ifstream file(filepath, std::ios::binary);
    if (!file) return false;
    
    // Read MIDI header (simplified)
    char header[4];
    file.read(header, 4);
    
    // Create default track
    auto track = std::make_shared<Track>("Imported MIDI");
    tracks.push_back(track);
    
    return true;
}

bool FileHandler::loadJSON(const std::string& filepath, std::vector<std::shared_ptr<Track>>& tracks) {
    if (!fileExists(filepath)) return false;
    
    std::ifstream file(filepath);
    if (!file) return false;
    
    // Parse JSON (simplified)
    auto track = std::make_shared<Track>("Imported Track");
    tracks.push_back(track);
    
    return true;
}

bool FileHandler::saveMIDI(const std::string& filepath, const std::vector<std::shared_ptr<Track>>& tracks) {
    std::ofstream file(filepath, std::ios::binary);
    if (!file) return false;
    
    // Write MIDI header (simplified)
    file.write("MThd", 4);
    uint32_t header_length = 6;
    file.write(reinterpret_cast<const char*>(&header_length), 4);
    
    uint16_t format = 0;
    uint16_t num_tracks = tracks.size();
    uint16_t division = 480;
    
    file.write(reinterpret_cast<const char*>(&format), 2);
    file.write(reinterpret_cast<const char*>(&num_tracks), 2);
    file.write(reinterpret_cast<const char*>(&division), 2);
    
    // Write track data (simplified)
    for (const auto& track : tracks) {
        file.write("MTrk", 4);
        uint32_t track_length = 0;
        file.write(reinterpret_cast<const char*>(&track_length), 4);
    }
    
    return true;
}

bool FileHandler::saveJSON(const std::string& filepath, const std::vector<std::shared_ptr<Track>>& tracks) {
    std::ofstream file(filepath);
    if (!file) return false;
    
    file << "{\n";
    file << "  \"tracks\": [\n";
    
    for (size_t i = 0; i < tracks.size(); ++i) {
        file << "    {\n";
        file << "      \"name\": \"" << tracks[i]->getName() << "\",\n";
        file << "      \"notes\": [\n";
        
        const auto& notes = tracks[i]->getNotes();
        for (size_t j = 0; j < notes.size(); ++j) {
            file << "        {\n";
            file << "          \"pitch\": " << (int)notes[j].getPitch() << ",\n";
            file << "          \"start\": " << notes[j].getStartTime() << ",\n";
            file << "          \"duration\": " << notes[j].getDuration() << ",\n";
            file << "          \"velocity\": " << (int)notes[j].getVelocity() << "\n";
            file << "        }";
            if (j < notes.size() - 1) file << ",";
            file << "\n";
        }
        
        file << "      ]\n";
        file << "    }";
        if (i < tracks.size() - 1) file << ",";
        file << "\n";
    }
    
    file << "  ]\n";
    file << "}\n";
    
    return true;
}

bool FileHandler::saveWAV(const std::string& filepath, const std::vector<float>& audio_data, uint32_t sample_rate) {
    // Simplified WAV export
    return true;
}

FileHandler::FileFormat FileHandler::detectFormat(const std::string& filepath) {
    if (filepath.ends_with(".mid") || filepath.ends_with(".midi")) {
        return FileFormat::MIDI;
    } else if (filepath.ends_with(".json")) {
        return FileFormat::JSON;
    } else if (filepath.ends_with(".wav")) {
        return FileFormat::WAV;
    }
    return FileFormat::JSON;
}

bool FileHandler::fileExists(const std::string& filepath) {
    return fs::exists(filepath);
}

uint8_t FileHandler::pitchFromName(const std::string& name) {
    // Convert note name like "C4" to MIDI pitch
    return 60; // Placeholder
}

} // namespace PianoEditor

#include "piano_editor.h"
#include "file_handler.h"
#include <iostream>
#include <SDL2/SDL.h>

namespace PianoEditor {

PianoEditor::PianoEditor()
    : renderer_(1400, 800), sequencer_(44100) {
}

PianoEditor::~PianoEditor() {
    shutdown();
}

bool PianoEditor::initialize() {
    if (!renderer_.initialize()) {
        std::cerr << "Failed to initialize renderer" << std::endl;
        return false;
    }
    
    // Create first track
    createTrack("Piano");
    
    // Setup audio engine
    audio_engine_.setSampleRate(44100);
    audio_engine_.setBufferSize(4096);
    
    return true;
}

void PianoEditor::run() {
    if (!initialize()) {
        std::cerr << "Failed to initialize application" << std::endl;
        return;
    }
    
    bool running = true;
    SDL_Event event;
    uint32_t last_update = SDL_GetTicks();
    
    while (running) {
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    running = false;
                    break;
                case SDL_KEYDOWN:
                    handleKeyEvent(event.key.keysym.sym, true);
                    break;
                case SDL_KEYUP:
                    handleKeyEvent(event.key.keysym.sym, false);
                    break;
                case SDL_MOUSEBUTTONDOWN:
                    handleMouseEvent(event.button.x, event.button.y, event.button.button, true);
                    break;
                case SDL_MOUSEBUTTONUP:
                    handleMouseEvent(event.button.x, event.button.y, event.button.button, false);
                    break;
            }
        }
        
        update();
        renderer_.render(*this);
        
        uint32_t current_ticks = SDL_GetTicks();
        uint32_t delta = current_ticks - last_update;
        last_update = current_ticks;
    }
    
    shutdown();
}

void PianoEditor::shutdown() {
    renderer_.shutdown();
}

std::shared_ptr<Track> PianoEditor::createTrack(const std::string& name) {
    std::string track_name = name.empty() ? "Track " + std::to_string(tracks_.size() + 1) : name;
    auto track = std::make_shared<Track>(track_name);
    tracks_.push_back(track);
    audio_engine_.addTrack(track);
    return track;
}

void PianoEditor::deleteTrack(size_t index) {
    if (index < tracks_.size()) {
        audio_engine_.removeTrack(index);
        tracks_.erase(tracks_.begin() + index);
        if (active_track_index_ >= tracks_.size() && active_track_index_ > 0) {
            active_track_index_--;
        }
    }
}

std::shared_ptr<Track> PianoEditor::getActiveTrack() const {
    if (active_track_index_ < tracks_.size()) {
        return tracks_[active_track_index_];
    }
    return nullptr;
}

void PianoEditor::setActiveTrack(size_t index) {
    if (index < tracks_.size()) {
        active_track_index_ = index;
    }
}

void PianoEditor::play() {
    sequencer_.start();
    audio_engine_.play();
}

void PianoEditor::pause() {
    sequencer_.pause();
    audio_engine_.pause();
}

void PianoEditor::stop() {
    sequencer_.stop();
    audio_engine_.stop();
}

void PianoEditor::setTempo(uint32_t bpm) {
    sequencer_.setTempo(bpm);
    audio_engine_.setTempo(bpm);
}

bool PianoEditor::loadFile(const std::string& filepath) {
    auto format = FileHandler::detectFormat(filepath);
    
    tracks_.clear();
    
    bool success = false;
    if (format == FileHandler::FileFormat::MIDI) {
        success = FileHandler::loadMIDI(filepath, tracks_);
    } else if (format == FileHandler::FileFormat::JSON) {
        success = FileHandler::loadJSON(filepath, tracks_);
    }
    
    if (success) {
        current_file_ = filepath;
        for (const auto& track : tracks_) {
            audio_engine_.addTrack(track);
        }
    }
    
    return success;
}

bool PianoEditor::saveFile(const std::string& filepath) {
    auto format = FileHandler::detectFormat(filepath);
    
    bool success = false;
    if (format == FileHandler::FileFormat::MIDI) {
        success = FileHandler::saveMIDI(filepath, tracks_);
    } else if (format == FileHandler::FileFormat::JSON) {
        success = FileHandler::saveJSON(filepath, tracks_);
    }
    
    if (success) {
        current_file_ = filepath;
    }
    
    return success;
}

void PianoEditor::undo() {
    if (!undo_stack_.empty()) {
        auto action = undo_stack_.back();
        undo_stack_.pop_back();
        redo_stack_.push_back(action);
    }
}

void PianoEditor::redo() {
    if (!redo_stack_.empty()) {
        auto action = redo_stack_.back();
        redo_stack_.pop_back();
        undo_stack_.push_back(action);
    }
}

void PianoEditor::selectAll() {
    auto track = getActiveTrack();
    if (track) {
        for (auto& note : track->getNotes()) {
            note.setSelected(true);
        }
    }
}

void PianoEditor::deleteSelected() {
    auto track = getActiveTrack();
    if (track) {
        track->deleteSelectedNotes();
    }
}

void PianoEditor::cut() {
    copy();
    deleteSelected();
}

void PianoEditor::copy() {
    // Implement clipboard functionality
}

void PianoEditor::paste() {
    // Implement clipboard functionality
}

void PianoEditor::handleInput() {
}

void PianoEditor::handleMouseEvent(int x, int y, int button, bool pressed) {
    if (pressed && button == SDL_BUTTON_LEFT) {
        // Handle note editing
        auto track = getActiveTrack();
        if (track) {
            // Simple note selection logic
        }
    }
}

void PianoEditor::handleKeyEvent(int key, bool pressed) {
    if (!pressed) return;
    
    switch (key) {
        case SDLK_SPACE:
            if (sequencer_.isPlaying()) {
                pause();
            } else {
                play();
            }
            break;
        case SDLK_DELETE:
            deleteSelected();
            break;
        case SDLK_a:
            if (SDL_GetModState() & KMOD_CTRL) {
                selectAll();
            }
            break;
        case SDLK_z:
            if (SDL_GetModState() & KMOD_CTRL) {
                undo();
            }
            break;
    }
}

void PianoEditor::update() {
    sequencer_.update(16); // Assume 60 FPS
}

} // namespace PianoEditor

int main() {
    PianoEditor::PianoEditor editor;
    editor.run();
    return 0;
}

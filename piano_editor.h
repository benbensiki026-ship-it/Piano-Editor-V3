#pragma once

#include "track.h"
#include "audio_engine.h"
#include "ui_renderer.h"
#include "sequencer.h"
#include "effects.h"
#include <memory>
#include <vector>
#include <string>

namespace PianoEditor {

/**
 * @class PianoEditor
 * @brief Main application class coordinating all components
 */
class PianoEditor {
public:
    PianoEditor();
    ~PianoEditor();
    
    // Application lifecycle
    bool initialize();
    void run();
    void shutdown();
    
    // Track management
    std::shared_ptr<Track> createTrack(const std::string& name = "");
    void deleteTrack(size_t index);
    [[nodiscard]] const std::vector<std::shared_ptr<Track>>& getTracks() const { return tracks_; }
    [[nodiscard]] std::vector<std::shared_ptr<Track>>& getTracks() { return tracks_; }
    [[nodiscard]] std::shared_ptr<Track> getActiveTrack() const;
    void setActiveTrack(size_t index);
    
    // Playback control
    void play();
    void pause();
    void stop();
    void setTempo(uint32_t bpm);
    
    // File operations
    bool loadFile(const std::string& filepath);
    bool saveFile(const std::string& filepath);
    
    // UI state
    [[nodiscard]] uint32_t getScrollX() const { return scroll_x_; }
    [[nodiscard]] uint32_t getScrollY() const { return scroll_y_; }
    void setScroll(uint32_t x, uint32_t y) { scroll_x_ = x; scroll_y_ = y; }
    
    [[nodiscard]] float getZoomLevel() const { return zoom_level_; }
    void setZoomLevel(float zoom) { zoom_level_ = std::clamp(zoom, 0.1f, 5.0f); }
    
    // Editing
    void undo();
    void redo();
    void selectAll();
    void deleteSelected();
    void cut();
    void copy();
    void paste();
    
    // Getters
    [[nodiscard]] AudioEngine& getAudioEngine() { return audio_engine_; }
    [[nodiscard]] Sequencer& getSequencer() { return sequencer_; }
    [[nodiscard]] UIRenderer& getRenderer() { return renderer_; }
    [[nodiscard]] bool isRunning() const { return is_running_; }
    
private:
    // Core components
    std::vector<std::shared_ptr<Track>> tracks_;
    AudioEngine audio_engine_;
    Sequencer sequencer_;
    UIRenderer renderer_;
    EffectChain master_effects_;
    
    // Application state
    bool is_running_ = true;
    size_t active_track_index_ = 0;
    uint32_t scroll_x_ = 0, scroll_y_ = 0;
    float zoom_level_ = 1.0f;
    std::string current_file_;
    
    // Edit history for undo/redo
    struct EditAction {
        std::vector<Note> before;
        std::vector<Note> after;
    };
    std::vector<EditAction> undo_stack_;
    std::vector<EditAction> redo_stack_;
    
    // Event handling
    void handleInput();
    void handleMouseEvent(int x, int y, int button, bool pressed);
    void handleKeyEvent(int key, bool pressed);
    
    // Update loop
    void update();
};

} // namespace PianoEditor

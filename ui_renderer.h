#pragma once

#include <SDL2/SDL.h>
#include <memory>
#include <vector>

namespace PianoEditor {

class PianoEditor;

/**
 * @class UIRenderer
 * @brief Handles all UI rendering and visualization
 */
class UIRenderer {
public:
    UIRenderer(int width, int height);
    ~UIRenderer();
    
    // Initialization
    bool initialize();
    void shutdown();
    
    // Rendering
    void render(const PianoEditor& editor);
    void clear();
    void present();
    
    // Getters
    [[nodiscard]] int getWidth() const { return width_; }
    [[nodiscard]] int getHeight() const { return height_; }
    [[nodiscard]] SDL_Window* getWindow() const { return window_; }
    [[nodiscard]] SDL_Renderer* getRenderer() const { return renderer_; }
    
private:
    int width_, height_;
    SDL_Window* window_ = nullptr;
    SDL_Renderer* renderer_ = nullptr;
    
    // Drawing helpers
    void drawGrid();
    void drawPianoRoll(const PianoEditor& editor);
    void drawNotes(const PianoEditor& editor);
    void drawTimeline();
    void drawToolbar();
    void drawStatusBar(const PianoEditor& editor);
    void drawKeyboard();
    
    void drawRect(int x, int y, int w, int h, uint8_t r, uint8_t g, uint8_t b);
    void fillRect(int x, int y, int w, int h, uint8_t r, uint8_t g, uint8_t b);
    void drawLine(int x1, int y1, int x2, int y2, uint8_t r, uint8_t g, uint8_t b);
    void drawText(const std::string& text, int x, int y, uint8_t r, uint8_t g, uint8_t b);
    
    // UI constants
    static constexpr int PIANO_ROLL_HEIGHT = 500;
    static constexpr int TIMELINE_HEIGHT = 30;
    static constexpr int TOOLBAR_HEIGHT = 40;
    static constexpr int KEY_WIDTH = 12;
    static constexpr int KEY_HEIGHT = 50;
};

} // namespace PianoEditor

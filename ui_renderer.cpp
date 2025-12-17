#include "ui_renderer.h"
#include "piano_editor.h"
#include <iostream>

namespace PianoEditor {

UIRenderer::UIRenderer(int width, int height)
    : width_(width), height_(height) {
}

UIRenderer::~UIRenderer() {
    shutdown();
}

bool UIRenderer::initialize() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL initialization failed: " << SDL_GetError() << std::endl;
        return false;
    }
    
    window_ = SDL_CreateWindow(
        "Piano Editor",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width_,
        height_,
        SDL_WINDOW_SHOWN
    );
    
    if (!window_) {
        std::cerr << "Window creation failed: " << SDL_GetError() << std::endl;
        return false;
    }
    
    renderer_ = SDL_CreateRenderer(
        window_,
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );
    
    if (!renderer_) {
        std::cerr << "Renderer creation failed: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window_);
        return false;
    }
    
    return true;
}

void UIRenderer::shutdown() {
    if (renderer_) {
        SDL_DestroyRenderer(renderer_);
        renderer_ = nullptr;
    }
    if (window_) {
        SDL_DestroyWindow(window_);
        window_ = nullptr;
    }
    SDL_Quit();
}

void UIRenderer::render(const PianoEditor& editor) {
    clear();
    
    drawGrid();
    drawPianoRoll(editor);
    drawNotes(editor);
    drawTimeline();
    drawToolbar();
    drawStatusBar(editor);
    drawKeyboard();
    
    present();
}

void UIRenderer::clear() {
    SDL_SetRenderDrawColor(renderer_, 20, 20, 25, 255);
    SDL_RenderClear(renderer_);
}

void UIRenderer::present() {
    SDL_RenderPresent(renderer_);
}

void UIRenderer::drawGrid() {
    SDL_SetRenderDrawColor(renderer_, 50, 50, 60, 255);
    
    // Vertical grid lines (every 100ms)
    for (int x = 0; x < width_; x += 50) {
        SDL_RenderDrawLine(renderer_, x, TOOLBAR_HEIGHT, x, height_ - 30);
    }
    
    // Horizontal grid lines (every semitone)
    for (int y = TOOLBAR_HEIGHT; y < height_ - 30; y += KEY_HEIGHT) {
        SDL_RenderDrawLine(renderer_, 0, y, width_, y);
    }
}

void UIRenderer::drawPianoRoll(const PianoEditor& editor) {
    // Background
    fillRect(0, TOOLBAR_HEIGHT, width_, PIANO_ROLL_HEIGHT, 25, 25, 30);
}

void UIRenderer::drawNotes(const PianoEditor& editor) {
    auto track = editor.getActiveTrack();
    if (!track) return;
    
    for (const auto& note : track->getNotes()) {
        int x = (note.getStartTime() / 10);
        int y = TOOLBAR_HEIGHT + (127 - note.getPitch()) * (KEY_HEIGHT / 2);
        int w = std::max(5, (int)(note.getDuration() / 10));
        int h = KEY_HEIGHT / 2;
        
        if (note.isSelected()) {
            fillRect(x, y, w, h, 100, 200, 255);
        } else {
            fillRect(x, y, w, h, 70, 150, 200);
        }
        
        drawRect(x, y, w, h, 150, 200, 255);
    }
}

void UIRenderer::drawTimeline() {
    fillRect(0, TOOLBAR_HEIGHT - TIMELINE_HEIGHT, width_, TIMELINE_HEIGHT, 35, 35, 40);
    
    SDL_SetRenderDrawColor(renderer_, 100, 100, 120, 255);
    for (int i = 0; i < 10; ++i) {
        int x = i * (width_ / 10);
        SDL_RenderDrawLine(renderer_, x, TOOLBAR_HEIGHT - TIMELINE_HEIGHT, x, TOOLBAR_HEIGHT);
    }
}

void UIRenderer::drawToolbar() {
    fillRect(0, 0, width_, TOOLBAR_HEIGHT, 40, 40, 45);
    
    // Draw toolbar buttons (simplified)
    fillRect(5, 5, 30, 30, 70, 150, 200);
    drawText("Play", 10, 10, 255, 255, 255);
    
    fillRect(40, 5, 30, 30, 70, 150, 200);
    drawText("Stop", 45, 10, 255, 255, 255);
    
    drawText("Piano Editor", 100, 15, 200, 200, 200);
}

void UIRenderer::drawStatusBar(const PianoEditor& editor) {
    fillRect(0, height_ - 30, width_, 30, 35, 35, 40);
    
    std::string status = "Tracks: " + std::to_string(editor.getTracks().size());
    drawText(status, 10, height_ - 20, 150, 150, 150);
}

void UIRenderer::drawKeyboard() {
    int keyboard_y = TOOLBAR_HEIGHT + PIANO_ROLL_HEIGHT;
    
    // Draw 88 piano keys
    for (int i = 0; i < 88; ++i) {
        int key_x = i * KEY_WIDTH;
        bool is_black = (i % 12 == 1) || (i % 12 == 2) || (i % 12 == 4) || 
                       (i % 12 == 5) || (i % 12 == 6);
        
        if (is_black) {
            fillRect(key_x, keyboard_y, KEY_WIDTH, KEY_HEIGHT / 2, 30, 30, 30);
        } else {
            fillRect(key_x, keyboard_y, KEY_WIDTH, KEY_HEIGHT, 200, 200, 200);
        }
        drawRect(key_x, keyboard_y, KEY_WIDTH, is_black ? KEY_HEIGHT / 2 : KEY_HEIGHT, 100, 100, 100);
    }
}

void UIRenderer::drawRect(int x, int y, int w, int h, uint8_t r, uint8_t g, uint8_t b) {
    SDL_SetRenderDrawColor(renderer_, r, g, b, 255);
    SDL_Rect rect = {x, y, w, h};
    SDL_RenderDrawRect(renderer_, &rect);
}

void UIRenderer::fillRect(int x, int y, int w, int h, uint8_t r, uint8_t g, uint8_t b) {
    SDL_SetRenderDrawColor(renderer_, r, g, b, 255);
    SDL_Rect rect = {x, y, w, h};
    SDL_RenderFillRect(renderer_, &rect);
}

void UIRenderer::drawLine(int x1, int y1, int x2, int y2, uint8_t r, uint8_t g, uint8_t b) {
    SDL_SetRenderDrawColor(renderer_, r, g, b, 255);
    SDL_RenderDrawLine(renderer_, x1, y1, x2, y2);
}

void UIRenderer::drawText(const std::string& text, int x, int y, uint8_t r, uint8_t g, uint8_t b) {
    // Simplified text rendering - in a real app you'd use SDL_ttf
    SDL_SetRenderDrawColor(renderer_, r, g, b, 255);
}

} // namespace PianoEditor

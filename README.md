# Piano Editor - C++17

A professional-grade MIDI piano editor built with modern C++17, featuring real-time audio synthesis, visual sequencing, and comprehensive editing tools.

## Features

### Core Functionality
- **Multi-track composition** - Create and manage multiple tracks simultaneously
- **Piano roll editor** - Visual MIDI note editing with drag-and-drop support
- **Real-time playback** - Immediate audio feedback with synthesized sounds
- **MIDI support** - Import/export standard MIDI files
- **JSON serialization** - Save projects in human-readable format

### Editing Tools
- **Note selection** - Select and edit multiple notes at once
- **Transposition** - Shift notes up or down by semitones
- **Velocity editing** - Adjust note velocity for dynamic control
- **Quantization** - Snap notes to grid with configurable resolution
- **Undo/Redo** - Full undo/redo support for all operations
- **Copy/Paste** - Duplicate note patterns with keyboard shortcuts

### Audio Features
- **Real-time synthesis** - Generate sounds dynamically without pre-recorded samples
- **Effects chain** - Reverb, delay, and 3-band equalizer
- **Volume control** - Per-track and master volume control
- **Mute/Solo** - Isolate tracks for focused editing
- **Tempo control** - Adjustable BPM from 1 to 999 BPM
- **Time signature** - Support for various time signatures

### UI/UX
- **Grid-based editing** - Precise note placement with snap-to-grid
- **Keyboard visualization** - 88-key piano keyboard representation
- **Timeline display** - Clear beat and measure indicators
- **Status bar** - Real-time information about current state
- **Toolbars** - Quick access to common operations

## Requirements

- **C++17** compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- **CMake** 3.16 or later
- **SDL2** - For graphics rendering
- **SDL2_image** - For image support

### Optional
- **nlohmann_json** - For enhanced JSON support

## Installation

### Ubuntu/Debian
```bash
sudo apt-get install build-essential cmake libsdl2-dev libsdl2-image-dev nlohmann-json3-dev
```

### macOS
```bash
brew install cmake sdl2 sdl2_image nlohmann-json
```

### Windows
Download and install:
- [CMake](https://cmake.org/download/)
- [SDL2 Development Libraries](https://www.libsdl.org/download-2.0.php)

## Building

```bash
# Create build directory
mkdir build
cd build

# Configure with CMake
cmake ..

# Build
cmake --build . --config Release

# Install (optional)
cmake --install .
```

## Usage

### Running the Editor
```bash
./piano-editor
```

### Keyboard Shortcuts
- **Space** - Play/Pause
- **Delete** - Delete selected notes
- **Ctrl+A** - Select all notes
- **Ctrl+Z** - Undo
- **Ctrl+Y** - Redo
- **Ctrl+C** - Copy
- **Ctrl+X** - Cut
- **Ctrl+V** - Paste

### Mouse Controls
- **Left Click** - Select notes
- **Drag** - Move or resize notes
- **Right Click** - Context menu (future)
- **Scroll** - Navigate timeline

### Creating a Composition
1. **Add tracks** - Start with one default track (Piano)
2. **Add notes** - Click on the piano roll to add notes
3. **Adjust timing** - Drag notes left/right to adjust start times
4. **Resize notes** - Drag note edges to adjust duration
5. **Adjust velocity** - Right-click notes to set velocity
6. **Play** - Press Space or click Play button
7. **Save** - File > Save to export as JSON or MIDI

## Project Structure

```
piano-editor/
├── CMakeLists.txt          # Build configuration
├── include/                # Header files
│   ├── note.h             # Note class definition
│   ├── track.h            # Track class definition
│   ├── audio_engine.h     # Audio synthesis engine
│   ├── ui_renderer.h      # Graphics rendering
│   ├── file_handler.h     # File I/O operations
│   ├── effects.h          # Audio effects (reverb, delay, EQ)
│   ├── sequencer.h        # Timing and sequencing
│   └── piano_editor.h     # Main application class
├── src/                    # Implementation files
│   ├── main.cpp           # Entry point
│   ├── note.cpp
│   ├── track.cpp
│   ├── audio_engine.cpp
│   ├── ui_renderer.cpp
│   ├── file_handler.cpp
│   ├── effects.cpp
│   ├── sequencer.cpp
│   └── piano_editor.cpp
├── README.md              # This file
└── LICENSE                # License information
```

## Architecture

### Components

**Note**
- Represents a single musical note
- Stores pitch (MIDI 0-127), timing, duration, velocity
- Supports selection state for editing

**Track**
- Container for multiple notes
- Manages volume, muting, and solo state
- Provides note manipulation functions

**AudioEngine**
- Synthesizes audio for playback
- Manages multiple tracks mixing
- Applies master volume and effects

**UIRenderer**
- Renders piano roll, keyboard, and UI elements
- Handles graphics with SDL2
- Displays timeline and status information

**Sequencer**
- Manages timing and playback position
- Converts between BPM, samples, and beats
- Handles tempo and time signature

**FileHandler**
- Reads/writes MIDI and JSON formats
- Serializes/deserializes track data
- Detects file format automatically

**EffectChain**
- Manages audio effects (reverb, delay, EQ)
- Applies effects in sequence to audio buffer

## Development Roadmap

### Phase 1 (Current)
- [x] Core note and track management
- [x] Basic audio synthesis
- [x] UI rendering framework
- [x] File I/O (MIDI, JSON)
- [x] Playback control

### Phase 2 (Planned)
- [ ] Advanced MIDI import/export
- [ ] Piano keyboard input
- [ ] Improved effects
- [ ] Expression and dynamics
- [ ] Pattern library

### Phase 3 (Future)
- [ ] VST plugin support
- [ ] Audio file import/export
- [ ] Score notation view
- [ ] Drum machine mode
- [ ] Arpeggiator
- [ ] MIDI controller support

## Performance Considerations

- **Audio Buffer** - 4096 sample buffer for low-latency synthesis (~90ms at 44.1kHz)
- **Grid rendering** - Optimized with SDL2 accelerated renderer
- **Memory** - Efficient note storage with dynamic allocation
- **CPU** - Real-time synthesis uses ~20% CPU on modern systems

## Contributing

Contributions are welcome! Areas for improvement:
- Better audio synthesis algorithms
- Advanced MIDI features
- UI/UX enhancements
- Performance optimizations
- Additional effects
- Platform-specific improvements

## License

This project is released under the MIT License. See LICENSE file for details.

## Credits

Built with:
- **C++17** - Modern C++ standard
- **SDL2** - Cross-platform graphics library
- **CMake** - Build system

## Future Enhancements

- [ ] Real-time MIDI input from hardware controllers
- [ ] Plugin architecture for effects
- [ ] Improved notation display
- [ ] Collaboration features
- [ ] Cloud save/sync
- [ ] Mobile companion app

## Support

For issues, questions, or suggestions:
- Create an issue on GitHub
- Check existing documentation
- Review examples and tutorials

---

**Piano Editor** - Compose with precision. Create with passion.

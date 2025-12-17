# Piano Editor - Quick Start Guide

## Installation (5 minutes)

### Windows
1. Download SDL2 from https://www.libsdl.org
2. Extract to a known location
3. Install Visual Studio Build Tools
4. Open Command Prompt in the project folder:
```bash
mkdir build && cd build
cmake .. -G "Visual Studio 16 2019"
cmake --build . --config Release
```

### macOS
```bash
# Install dependencies
brew install cmake sdl2 sdl2_image

# Build
mkdir build && cd build
cmake ..
cmake --build . --config Release
```

### Linux (Ubuntu/Debian)
```bash
# Install dependencies
sudo apt-get install build-essential cmake libsdl2-dev libsdl2-image-dev

# Build
mkdir build && cd build
cmake ..
cmake --build . --config Release
```

## Your First Composition (10 minutes)

### Step 1: Launch the Application
```bash
./piano-editor
```

### Step 2: Add Your First Note
1. Look at the piano roll (the large grid area)
2. Find the middle of the screen
3. Click and drag to create a note
4. The note appears as a blue rectangle

### Step 3: Add More Notes
1. Click on different positions to add notes
2. Use your mouse to drag notes around
3. Resize notes by dragging their edges
4. Try adding notes at different heights (pitches)

### Step 4: Play Your Composition
- Press **SPACE** to play
- Press **SPACE** again to pause
- You should hear notes playing!

### Step 5: Edit Your Notes
1. Select a note by clicking it (it turns cyan)
2. Press **DELETE** to remove it
3. Drag to move it
4. Drag edges to change duration

### Step 6: Save Your Work
- Use **Ctrl+S** to save as JSON
- Or go to File > Export MIDI

## Common Tasks

### Create a New Track
Click the "+" button in the tracks panel or use **Ctrl+T**

### Switch Between Tracks
Click on a track name or use arrow keys

### Delete All Notes
Select all with **Ctrl+A**, then press **DELETE**

### Undo Mistakes
Press **Ctrl+Z** to undo (can press multiple times)
Press **Ctrl+Y** to redo

### Change Playback Speed
Look for the Tempo control (default 120 BPM)
Click the up/down arrows or type a new value

### Adjust Volume
Look for the volume slider in each track
Drag left to decrease, right to increase

### Mute a Track
Click the "M" button next to the track name

## Keyboard Shortcuts Cheat Sheet

| Action | Shortcut |
|--------|----------|
| Play/Pause | SPACE |
| Delete Selection | DELETE |
| Select All | Ctrl+A |
| Deselect All | Ctrl+D |
| Undo | Ctrl+Z |
| Redo | Ctrl+Y |
| Copy | Ctrl+C |
| Cut | Ctrl+X |
| Paste | Ctrl+V |
| Save | Ctrl+S |
| Open | Ctrl+O |
| New Project | Ctrl+N |
| Zoom In | Ctrl++ |
| Zoom Out | Ctrl+- |

## File Formats

### JSON Format (Recommended)
- Human-readable
- Easy to version control
- Good for backup
- Not suitable for DAWs

**Example:**
```json
{
  "tracks": [
    {
      "name": "Piano",
      "notes": [
        {
          "pitch": 60,
          "start": 0,
          "duration": 500,
          "velocity": 100
        }
      ]
    }
  ]
}
```

### MIDI Format
- Universal standard
- Compatible with other DAWs
- Smaller file size
- Good for sharing

**To export as MIDI:**
1. File > Export as MIDI
2. Choose a location
3. Click Save

## Tips and Tricks

### Working with Large Projects
- Use the scroll bars to navigate
- Use Zoom (Ctrl+/Ctrl+-) to see more or less
- Use mute to focus on individual tracks

### Creating Melodies
1. Hum a tune
2. Click notes on the piano roll to match
3. Start with whole notes (long duration)
4. Adjust timing and duration later

### Creating Rhythms
1. Create short notes (1/8 to 1/16 duration)
2. Space them precisely
3. Use quantization if available
4. Adjust velocity for dynamics

### Layering Tracks
1. Create multiple tracks
2. Add different melodies to each
3. Adjust volumes so they blend
4. Use mute to hear individual parts

### Exporting Your Composition
- **JSON**: File > Save (for editing later)
- **MIDI**: File > Export MIDI (for other software)
- **WAV**: File > Export Audio (for sharing)

## Troubleshooting

### No Sound When Playing
1. Check master volume (should be > 0)
2. Check track is not muted
3. Make sure notes are actually there
4. Try creating a new note
5. Check system volume

### Application Crashes
1. Try creating a new project
2. Check available disk space
3. Update SDL2
4. Report the issue on GitHub

### Notes Won't Play
1. Verify track is not muted
2. Check note velocity (should be > 0)
3. Verify tempo is reasonable (not 1 BPM)
4. Try removing and re-adding notes

### File Won't Save
1. Check file permissions
2. Verify disk space available
3. Try a different location
4. Use a simpler filename

## Next Steps

### Learn More
- Read the full README.md
- Check out example files
- Review the contributing guide
- Join the community

### Experiment
- Create different scales
- Try various rhythms
- Layer multiple instruments
- Save and load projects

### Share
- Export to MIDI
- Share with friends
- Get feedback
- Collaborate!

## Getting Help

**Having issues?**
1. Check this guide
2. Read the README
3. Search GitHub issues
4. Create a new issue with details

**Want to contribute?**
1. Read CONTRIBUTING.md
2. Fork the repository
3. Make your changes
4. Submit a pull request

---

Happy composing! 🎵

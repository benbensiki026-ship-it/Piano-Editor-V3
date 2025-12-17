# Contributing to Piano Editor

Thank you for considering contributing to Piano Editor! We welcome contributions of all kinds.

## Code of Conduct

We are committed to providing a welcoming and inclusive environment. Please be respectful and constructive in all interactions.

## Getting Started

### Fork and Clone
```bash
git clone https://github.com/YOUR_USERNAME/piano-editor.git
cd piano-editor
```

### Set Up Development Environment
```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### Create a Feature Branch
```bash
git checkout -b feature/your-feature-name
```

## Development Guidelines

### C++ Standards
- Use **C++17** features
- Follow **const-correctness** principles
- Use **smart pointers** (std::shared_ptr, std::unique_ptr)
- Avoid raw pointers when possible
- Use meaningful variable names

### Code Style
- Indent with 4 spaces (no tabs)
- Line length: max 100 characters
- Use `camelCase` for variables and functions
- Use `PascalCase` for classes
- Use `UPPER_CASE` for constants
- Add documentation comments for public APIs

### Example Code Style
```cpp
class MyClass {
public:
    /// Processes audio data
    /// @param buffer Pointer to audio data
    /// @param frames Number of frames to process
    void processAudio(float* buffer, uint32_t frames);
    
    [[nodiscard]] int getValue() const { return value_; }
    
private:
    int value_ = 0;
};
```

### Documentation
- Add Doxygen-style comments for public functions
- Explain complex algorithms
- Include usage examples for new features
- Update README.md for major features

### Testing
- Test your changes locally before submitting
- Test on multiple platforms if possible
- Verify no regressions in existing functionality

## Making Changes

### Commit Messages
Use clear, descriptive commit messages:
```
Add piano keyboard input support

- Implement MIDI input handler
- Map physical keys to MIDI notes
- Add velocity from key press duration
```

Avoid:
```
fix bug
update stuff
work in progress
```

### Commit Process
1. Make focused commits (one feature per commit when possible)
2. Push to your fork
3. Create a Pull Request against the main repository

## Pull Request Process

1. **Title**: Clear, descriptive title
2. **Description**: 
   - What problem does this solve?
   - How was it tested?
   - Any breaking changes?
3. **Linked Issues**: Reference any related issues
4. **Checklist**:
   - [ ] Code follows style guidelines
   - [ ] Documentation updated
   - [ ] No new warnings introduced
   - [ ] Tested locally
   - [ ] Commits are logical and descriptive

## Bug Reports

When reporting bugs, include:
- **OS and version**
- **Steps to reproduce**
- **Expected behavior**
- **Actual behavior**
- **Error messages or logs**
- **Screenshots if applicable**

### Bug Report Template
```markdown
**Describe the bug**
A clear description of what the bug is.

**To reproduce**
Steps to reproduce the behavior:
1. ...
2. ...

**Expected behavior**
What should happen

**Actual behavior**
What actually happens

**Environment**
- OS: [e.g., Ubuntu 20.04, macOS 11.5]
- Compiler: [e.g., GCC 9.3, Clang 12]
- Version: [commit hash or version]

**Logs**
```
paste error messages here
```
```

## Feature Requests

We love feature ideas! Please provide:
- **Clear description** of the feature
- **Use case** - why would this be useful?
- **Implementation notes** - if you have ideas
- **Examples** - how would users interact with it?

## Areas for Contribution

### High Priority
- [ ] Performance optimizations
- [ ] MIDI import/export improvements
- [ ] UI/UX enhancements
- [ ] Bug fixes

### Medium Priority
- [ ] Additional effects
- [ ] Pattern library
- [ ] Expression handling
- [ ] Documentation

### Lower Priority
- [ ] Advanced features
- [ ] VST support
- [ ] Experimental features

## Development Tools

### Recommended
- **Editor**: VS Code, CLion, Vim
- **Debugger**: GDB, LLDB, Visual Studio Debugger
- **Profiler**: Valgrind, Instruments
- **Linter**: clang-tidy

### Build and Test
```bash
# Clean build
rm -rf build && mkdir build && cd build
cmake .. && cmake --build .

# Run with debugging
./piano-editor --debug

# Run sanitizers
cmake .. -DCMAKE_CXX_FLAGS="-fsanitize=address"
```

## Documentation Contributions

We need help with:
- Tutorials for new features
- API documentation improvements
- Platform-specific guides
- Video walkthroughs
- Example projects

## Getting Help

- **GitHub Discussions** - Ask questions
- **Issues** - Report bugs and request features
- **Documentation** - Check README and docs/
- **Community** - Be respectful and constructive

## Recognition

Contributors will be:
- Added to CONTRIBUTORS.md
- Credited in release notes
- Recognized in documentation

## Legal

By contributing, you agree that your contributions will be licensed under the MIT License.

## Questions?

Feel free to open an issue or start a discussion. We're here to help!

---

**Thank you for helping make Piano Editor better!** 🎹

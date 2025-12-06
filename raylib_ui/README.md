# Raylib + Raygui UI Demo

A comprehensive UI prototype demonstrating how game engines can be used to build smooth, performant web interfaces.

## Features

- **Interactive Widgets**: Buttons, sliders, text input, color picker, dropdown menus
- **Drawing Canvas**: Real-time drawing synced with color picker
- **Particle Effects**: Visual feedback on interactions
- **Performance Metrics**: Live FPS counter and frame timing
- **WASM Compatible**: Runs directly in the browser via WebAssembly

## Tech Stack

- **Raylib 5.0** - Game development library
- **Raygui** - Immediate-mode GUI library
- **Emscripten** - C/C++ to WebAssembly compiler

## Quick Start

### Prerequisites

```bash
# macOS
brew install raylib emscripten
```

### Build & Run

```bash
# Download dependencies
make setup

# Build for web (WASM)
make wasm-standalone

# Start local server
make serve
# Open http://localhost:8080/demo.html
```

### Native Build (macOS)

```bash
brew install raylib raygui
make native
./build/demo
```

## Project Structure

```
raylib_ui/
├── main.c          # Main application (raygui widgets + effects)
├── Makefile        # Build system for native + WASM
├── shell.html      # HTML template for WASM embedding
├── raygui.h        # Raygui header (downloaded via make setup)
└── README.md       # This file
```

## Learning Outcomes

1. **Immediate-Mode GUI**: Understand how game engines handle UI differently from DOM-based frameworks
2. **WASM Pipeline**: Learn the Emscripten compilation process
3. **60 FPS UI**: Experience hardware-accelerated rendering for interfaces
4. **C for Web**: See how low-level languages compile to WebAssembly

## Why Game Engine UIs?

- **Performance**: Direct GPU access, no DOM overhead
- **Consistency**: Pixel-perfect rendering across platforms
- **Interactivity**: Smooth animations and transitions
- **Portability**: Same code runs native, web, mobile

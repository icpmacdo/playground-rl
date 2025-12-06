# Raylib + Raygui UI Demo Makefile
# Supports both native (macOS) and WebAssembly builds

# Compiler settings
CC = gcc
EMCC = emcc

# Project name
PROJECT = demo

# Directories
SRC_DIR = .
BUILD_DIR = build

# Raylib paths (adjust if needed)
RAYLIB_PATH ?= /opt/homebrew/opt/raylib
RAYGUI_PATH ?= /opt/homebrew/opt/raygui

# Include/Library paths for native build
CFLAGS = -Wall -std=c99 -O2
NATIVE_INCLUDES = -I$(RAYLIB_PATH)/include -I$(RAYGUI_PATH)/include
NATIVE_LIBS = -L$(RAYLIB_PATH)/lib -lraylib -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo

# Emscripten settings for WASM
WASM_FLAGS = -Wall -std=c99 -O2 -s USE_GLFW=3 -s ASYNCIFY -s TOTAL_MEMORY=67108864
WASM_FLAGS += -s EXPORTED_RUNTIME_METHODS=ccall
WASM_FLAGS += --shell-file shell.html
WASM_FLAGS += -DPLATFORM_WEB

# Raylib web release (download from GitHub releases)
RAYLIB_WEB_PATH ?= raylib-web

.PHONY: all native wasm clean setup help

all: help

help:
	@echo "Raylib + Raygui UI Demo - Build Commands"
	@echo ""
	@echo "  make setup      - Download dependencies (raylib headers)"
	@echo "  make native     - Build native macOS app"
	@echo "  make wasm       - Build WebAssembly version"
	@echo "  make serve      - Start local web server"
	@echo "  make clean      - Remove build artifacts"

# ================== Setup ==================
setup:
	@echo "Setting up dependencies..."
	@mkdir -p $(BUILD_DIR)
	@mkdir -p deps
	# Download raygui header
	@curl -sL https://raw.githubusercontent.com/raysan5/raygui/master/src/raygui.h -o raygui.h
	@echo "Downloaded raygui.h"
	# For WASM builds, we need raylib compiled for web
	@echo ""
	@echo "For WASM builds, you'll need:"
	@echo "  1. Install Emscripten: brew install emscripten"
	@echo "  2. Download raylib for web from:"
	@echo "     https://github.com/raysan5/raylib/releases"
	@echo ""
	@echo "For native builds:"
	@echo "  brew install raylib raygui"

# ================== Native Build ==================
native: $(BUILD_DIR)/$(PROJECT)
	@echo "Native build complete: $(BUILD_DIR)/$(PROJECT)"

$(BUILD_DIR)/$(PROJECT): main.c raygui.h
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(NATIVE_INCLUDES) main.c -o $@ $(NATIVE_LIBS)

# ================== WASM Build ==================
wasm: $(BUILD_DIR)/$(PROJECT).html
	@echo "WASM build complete!"
	@echo "Files: $(BUILD_DIR)/$(PROJECT).html, $(PROJECT).js, $(PROJECT).wasm"
	@echo ""
	@echo "To test: make serve"

$(BUILD_DIR)/$(PROJECT).html: main.c shell.html raygui.h
	@mkdir -p $(BUILD_DIR)
	$(EMCC) main.c -o $(BUILD_DIR)/$(PROJECT).html $(WASM_FLAGS) \
		-I. \
		-L$(RAYLIB_WEB_PATH)/lib -lraylib \
		-I$(RAYLIB_WEB_PATH)/include

# ================== Development Server ==================
serve:
	@echo "Starting web server at http://localhost:8080"
	@echo "Open: http://localhost:8080/$(PROJECT).html"
	@cd $(BUILD_DIR) && python3 -m http.server 8080

# ================== Standalone WASM (uses prebuilt raylib) ==================
wasm-standalone: main.c shell.html raygui.h
	@mkdir -p $(BUILD_DIR)
	@echo "Building standalone WASM with raylib from GitHub..."
	@if [ ! -d "raylib-web" ]; then \
		echo "Downloading raylib 5.0 for web..."; \
		curl -sL https://github.com/raysan5/raylib/releases/download/5.0/raylib-5.0_webassembly.zip -o raylib-web.zip; \
		unzip -q raylib-web.zip -d raylib-web-tmp; \
		mv raylib-web-tmp/raylib-5.0_webassembly raylib-web; \
		rm -rf raylib-web-tmp raylib-web.zip; \
	fi
	$(EMCC) main.c -o $(BUILD_DIR)/$(PROJECT).html \
		-Os -Wall -std=c99 \
		-Iraylib-web/include -I. \
		-Lraylib-web/lib -lraylib \
		-s USE_GLFW=3 -s ASYNCIFY \
		-s TOTAL_MEMORY=67108864 \
		--shell-file shell.html \
		-DPLATFORM_WEB
	@echo "Build complete! Run: make serve"

# ================== Clean ==================
clean:
	rm -rf $(BUILD_DIR)
	rm -f raygui.h

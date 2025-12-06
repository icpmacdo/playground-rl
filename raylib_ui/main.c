/*******************************************************************************************
*   Raylib + Raygui UI Demo - WASM Compatible
*   
*   Demonstrates game-engine based UI development with immediate-mode widgets
*   Compiles to both native and WebAssembly
********************************************************************************************/

#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

// Application state
typedef struct {
    // Slider values
    float sliderValue;
    float progressValue;
    
    // Input state
    char textBoxText[64];
    bool textBoxEditMode;
    
    // Toggle state
    bool toggleActive;
    bool checkBox1;
    bool checkBox2;
    
    // Dropdown state
    int dropdownActive;
    bool dropdownEditMode;
    
    // Spinner state
    int spinnerValue;
    bool spinnerEditMode;
    
    // Color picker
    Color colorPickerValue;
    
    // Drawing canvas state
    Vector2 lastMousePos;
    bool isDrawing;
    
    // Animation state
    float animTime;
    int particleCount;
    
    // Theme
    int currentStyle;
} AppState;

// Particle for canvas effects
typedef struct {
    Vector2 pos;
    Vector2 vel;
    Color color;
    float life;
    float size;
} Particle;

#define MAX_PARTICLES 200
static Particle particles[MAX_PARTICLES];
static int activeParticles = 0;

// Function prototypes
void SpawnParticle(Vector2 pos, Color color);
void UpdateParticles(float dt);
void DrawParticles(void);
void DrawAnimatedBackground(float time);

#if defined(PLATFORM_WEB)
    #include <emscripten/emscripten.h>
#endif

// Global state (needed for web main loop)
static AppState state = {0};
static RenderTexture2D canvasTexture;
static int screenWidth = 1200;
static int screenHeight = 800;

void UpdateDrawFrame(void);

int main(void)
{
    // Initialization
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(screenWidth, screenHeight, "Raylib + Raygui UI Demo - Game Engine UI Prototype");
    
    // Initialize state
    state.sliderValue = 50.0f;
    state.progressValue = 0.0f;
    strcpy(state.textBoxText, "Type here...");
    state.colorPickerValue = (Color){ 255, 100, 100, 255 };
    state.spinnerValue = 5;
    state.animTime = 0;
    
    // Create canvas for drawing
    canvasTexture = LoadRenderTexture(400, 300);
    BeginTextureMode(canvasTexture);
    ClearBackground(RAYWHITE);
    EndTextureMode();
    
    // Set custom style
    GuiSetStyle(DEFAULT, TEXT_SIZE, 16);
    GuiSetStyle(DEFAULT, TEXT_SPACING, 2);
    
#if defined(PLATFORM_WEB)
    emscripten_set_main_loop(UpdateDrawFrame, 60, 1);
#else
    SetTargetFPS(60);
    while (!WindowShouldClose())
    {
        UpdateDrawFrame();
    }
#endif

    // Cleanup
    UnloadRenderTexture(canvasTexture);
    CloseWindow();
    
    return 0;
}

void UpdateDrawFrame(void)
{
    float dt = GetFrameTime();
    state.animTime += dt;
    
    // Progress bar now controlled by slider instead of auto-cycling
    
    // Particles disabled for cleaner UI
    
    // Canvas drawing
    if (CheckCollisionPointRec(GetMousePosition(), (Rectangle){800, 200, 380, 280}))
    {
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            Vector2 mousePos = GetMousePosition();
            Vector2 canvasPos = (Vector2){ mousePos.x - 800, mousePos.y - 200 };
            
            BeginTextureMode(canvasTexture);
            if (state.isDrawing)
            {
                DrawLineEx(state.lastMousePos, canvasPos, 4.0f, state.colorPickerValue);
            }
            DrawCircleV(canvasPos, 2.0f, state.colorPickerValue);
            EndTextureMode();
            
            state.lastMousePos = canvasPos;
            state.isDrawing = true;
            
            // Drawing without particle effects
        }
        else
        {
            state.isDrawing = false;
        }
    }
    else
    {
        state.isDrawing = false;
    }
    
    // Drawing
    BeginDrawing();
    
    // Animated background
    DrawAnimatedBackground(state.animTime);
    
    // Draw semi-transparent overlay for readability
    DrawRectangle(0, 0, screenWidth, screenHeight, (Color){20, 20, 30, 200});
    
    // Static title (no animation)
    int titleWidth = MeasureText("RAYLIB + RAYGUI UI DEMO", 32);
    DrawText("RAYLIB + RAYGUI UI DEMO", 
             screenWidth/2 - titleWidth/2, 
             20, 
             32, 
             (Color){100, 200, 255, 255});
    
    DrawText("Game Engine UI • Compiled to WebAssembly", screenWidth/2 - 180, 60, 16, LIGHTGRAY);
    
    // ================== LEFT PANEL - Basic Controls ==================
    GuiGroupBox((Rectangle){20, 100, 360, 280}, "Basic Controls");
    
    // Buttons
    GuiButton((Rectangle){40, 130, 150, 40}, "Primary Button");
    
    GuiButton((Rectangle){210, 130, 150, 40}, "Secondary");
    
    // Slider with label
    GuiLabel((Rectangle){40, 190, 100, 20}, TextFormat("Slider: %.0f", state.sliderValue));
    GuiSliderBar((Rectangle){140, 190, 200, 20}, NULL, NULL, &state.sliderValue, 0, 100);
    
    // Progress bar (linked to slider value)
    GuiLabel((Rectangle){40, 230, 100, 20}, "Progress:");
    GuiProgressBar((Rectangle){140, 230, 200, 20}, NULL, NULL, &state.sliderValue, 0, 100);
    
    // Toggle
    GuiLabel((Rectangle){40, 270, 100, 20}, "Toggle:");
    GuiToggle((Rectangle){140, 270, 80, 25}, state.toggleActive ? "ON" : "OFF", &state.toggleActive);
    
    // Checkboxes
    GuiCheckBox((Rectangle){40, 310, 20, 20}, "Option A", &state.checkBox1);
    GuiCheckBox((Rectangle){180, 310, 20, 20}, "Option B", &state.checkBox2);
    
    // Text input
    GuiLabel((Rectangle){40, 350, 100, 20}, "Text Input:");
    if (GuiTextBox((Rectangle){140, 345, 200, 30}, state.textBoxText, 64, state.textBoxEditMode))
    {
        state.textBoxEditMode = !state.textBoxEditMode;
    }
    
    // ================== MIDDLE PANEL - Advanced Controls ==================
    GuiGroupBox((Rectangle){400, 100, 380, 280}, "Advanced Controls");
    
    // Dropdown
    GuiLabel((Rectangle){420, 130, 100, 20}, "Dropdown:");
    if (GuiDropdownBox((Rectangle){520, 125, 200, 30}, 
                       "Option 1;Option 2;Option 3;Option 4", 
                       &state.dropdownActive, 
                       state.dropdownEditMode))
    {
        state.dropdownEditMode = !state.dropdownEditMode;
    }
    
    // Spinner
    GuiLabel((Rectangle){420, 180, 100, 20}, "Spinner:");
    if (GuiSpinner((Rectangle){520, 175, 150, 30}, NULL, &state.spinnerValue, 0, 100, state.spinnerEditMode))
    {
        state.spinnerEditMode = !state.spinnerEditMode;
    }
    
    // Color picker
    GuiLabel((Rectangle){420, 230, 150, 20}, "Color Picker:");
    GuiColorPicker((Rectangle){420, 255, 200, 100}, NULL, &state.colorPickerValue);
    
    // Color preview
    DrawRectangle(640, 255, 100, 100, state.colorPickerValue);
    DrawRectangleLinesEx((Rectangle){640, 255, 100, 100}, 2, DARKGRAY);
    DrawText(TextFormat("R:%d G:%d B:%d", 
                        state.colorPickerValue.r, 
                        state.colorPickerValue.g, 
                        state.colorPickerValue.b), 
             640, 360, 12, LIGHTGRAY);
    
    // ================== RIGHT PANEL - Canvas ==================
    GuiGroupBox((Rectangle){800, 100, 380, 400}, "Drawing Canvas");
    
    DrawText("Draw with your mouse!", 820, 130, 16, LIGHTGRAY);
    DrawText("Color synced with picker", 820, 150, 14, DARKGRAY);
    
    // Canvas background
    DrawRectangle(810, 180, 360, 280, RAYWHITE);
    
    // Draw canvas texture (flipped because render textures are inverted)
    DrawTextureRec(canvasTexture.texture, 
                   (Rectangle){0, 0, (float)canvasTexture.texture.width, -(float)canvasTexture.texture.height},
                   (Vector2){810, 180}, WHITE);
    
    DrawRectangleLinesEx((Rectangle){810, 180, 360, 280}, 2, DARKGRAY);
    
    // Clear canvas button
    if (GuiButton((Rectangle){810, 470, 170, 30}, "Clear Canvas"))
    {
        BeginTextureMode(canvasTexture);
        ClearBackground(RAYWHITE);
        EndTextureMode();
    }
    
    // ================== BOTTOM PANEL - Performance & Info ==================
    GuiGroupBox((Rectangle){20, 400, 760, 100}, "Performance Metrics");
    
    // FPS display with color coding
    int fps = GetFPS();
    Color fpsColor = fps >= 55 ? GREEN : (fps >= 30 ? YELLOW : RED);
    DrawText(TextFormat("FPS: %d", fps), 40, 430, 24, fpsColor);
    
    // Frame time
    DrawText(TextFormat("Frame Time: %.2f ms", GetFrameTime() * 1000.0f), 40, 460, 16, LIGHTGRAY);
    
    // Mouse position
    Vector2 mousePos = GetMousePosition();
    DrawText(TextFormat("Mouse: (%.0f, %.0f)", mousePos.x, mousePos.y), 250, 430, 16, LIGHTGRAY);
    
    // Active particles
    DrawText(TextFormat("Particles: %d/%d", activeParticles, MAX_PARTICLES), 250, 460, 16, LIGHTGRAY);
    
    // Widget states
    DrawText(TextFormat("Slider: %.1f | Spinner: %d | Toggle: %s", 
                        state.sliderValue, 
                        state.spinnerValue,
                        state.toggleActive ? "ON" : "OFF"), 
             450, 430, 14, LIGHTGRAY);
    
    DrawText(TextFormat("Checkboxes: [%c] [%c] | Dropdown: %d", 
                        state.checkBox1 ? 'X' : ' ',
                        state.checkBox2 ? 'X' : ' ',
                        state.dropdownActive), 
             450, 455, 14, LIGHTGRAY);
    
    // Particles disabled
    
    // Tech info footer
    DrawText("Built with Raylib 5.0 + Raygui | Immediate-Mode GUI | OpenGL ES 2.0 / WebGL", 
             screenWidth/2 - 270, screenHeight - 25, 14, (Color){100, 100, 120, 255});
    
    EndDrawing();
}

void DrawAnimatedBackground(float time)
{
    // Animated gradient background
    for (int y = 0; y < screenHeight; y += 4)
    {
        float hue = fmodf(time * 10.0f + y * 0.1f, 360.0f);
        float saturation = 0.3f + 0.1f * sinf(time + y * 0.01f);
        float value = 0.15f + 0.05f * sinf(time * 0.5f + y * 0.02f);
        
        // Simple HSV to RGB
        int hi = (int)(hue / 60.0f) % 6;
        float f = hue / 60.0f - hi;
        float p = value * (1 - saturation);
        float q = value * (1 - f * saturation);
        float t = value * (1 - (1 - f) * saturation);
        
        float r, g, b;
        switch (hi) {
            case 0: r = value; g = t; b = p; break;
            case 1: r = q; g = value; b = p; break;
            case 2: r = p; g = value; b = t; break;
            case 3: r = p; g = q; b = value; break;
            case 4: r = t; g = p; b = value; break;
            default: r = value; g = p; b = q; break;
        }
        
        DrawRectangle(0, y, screenWidth, 4, 
                     (Color){(unsigned char)(r * 255), 
                            (unsigned char)(g * 255), 
                            (unsigned char)(b * 255), 255});
    }
}

void SpawnParticle(Vector2 pos, Color color)
{
    if (activeParticles < MAX_PARTICLES)
    {
        Particle* p = &particles[activeParticles++];
        p->pos = pos;
        p->vel = (Vector2){
            (float)(GetRandomValue(-100, 100)) / 50.0f,
            (float)(GetRandomValue(-150, -50)) / 50.0f
        };
        p->color = color;
        p->life = 1.0f;
        p->size = (float)GetRandomValue(3, 8);
    }
}

void UpdateParticles(float dt)
{
    for (int i = activeParticles - 1; i >= 0; i--)
    {
        Particle* p = &particles[i];
        p->pos.x += p->vel.x;
        p->pos.y += p->vel.y;
        p->vel.y += 3.0f * dt; // Gravity
        p->life -= dt * 2.0f;
        
        if (p->life <= 0)
        {
            // Remove particle by swapping with last
            particles[i] = particles[--activeParticles];
        }
    }
}

void DrawParticles(void)
{
    for (int i = 0; i < activeParticles; i++)
    {
        Particle* p = &particles[i];
        Color c = p->color;
        c.a = (unsigned char)(p->life * 255);
        DrawCircleV(p->pos, p->size * p->life, c);
    }
}

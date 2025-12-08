/*
 * color_utils.h - Color Manipulation Utilities
 *
 * Comprehensive color utilities including conversions between color spaces,
 * blending modes, gradients, and color harmonies.
 *
 * USAGE:
 *   #define COLOR_UTILS_IMPLEMENTATION
 *   #include "color_utils.h"
 *
 * COLOR FORMATS:
 *   - RGBA: Red, Green, Blue, Alpha (0-255)
 *   - RGB01: Red, Green, Blue (0.0-1.0)
 *   - HSV: Hue (0-360), Saturation (0-1), Value (0-1)
 *   - HSL: Hue (0-360), Saturation (0-1), Lightness (0-1)
 *   - HEX: #RRGGBB or #RRGGBBAA string
 *
 * LICENSE: MIT (same as raylib)
 */

#ifndef COLOR_UTILS_H
#define COLOR_UTILS_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/*==============================================================================
 * TYPE DEFINITIONS
 *============================================================================*/

// RGBA color (8-bit per channel)
typedef struct ColorRGBA {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
} ColorRGBA;

// RGB color with floating point (0.0-1.0)
typedef struct ColorRGB01 {
    float r;
    float g;
    float b;
} ColorRGB01;

// RGBA color with floating point (0.0-1.0)
typedef struct ColorRGBA01 {
    float r;
    float g;
    float b;
    float a;
} ColorRGBA01;

// HSV color (Hue-Saturation-Value)
typedef struct ColorHSV {
    float h;    // Hue: 0-360
    float s;    // Saturation: 0-1
    float v;    // Value: 0-1
} ColorHSV;

// HSL color (Hue-Saturation-Lightness)
typedef struct ColorHSL {
    float h;    // Hue: 0-360
    float s;    // Saturation: 0-1
    float l;    // Lightness: 0-1
} ColorHSL;

// LAB color (CIE L*a*b*)
typedef struct ColorLAB {
    float l;    // Lightness: 0-100
    float a;    // Green-Red: -128 to 127
    float b;    // Blue-Yellow: -128 to 127
} ColorLAB;

// XYZ color (CIE XYZ)
typedef struct ColorXYZ {
    float x;
    float y;
    float z;
} ColorXYZ;

// Blend modes
typedef enum BlendMode {
    BLEND_NORMAL = 0,
    BLEND_MULTIPLY,
    BLEND_SCREEN,
    BLEND_OVERLAY,
    BLEND_DARKEN,
    BLEND_LIGHTEN,
    BLEND_COLOR_DODGE,
    BLEND_COLOR_BURN,
    BLEND_HARD_LIGHT,
    BLEND_SOFT_LIGHT,
    BLEND_DIFFERENCE,
    BLEND_EXCLUSION,
    BLEND_ADD,
    BLEND_SUBTRACT
} BlendMode;

/*==============================================================================
 * COLOR CONSTRUCTORS
 *============================================================================*/

// Create colors
ColorRGBA color_rgba(uint8_t r, uint8_t g, uint8_t b, uint8_t a);
ColorRGBA color_rgb(uint8_t r, uint8_t g, uint8_t b);
ColorRGBA color_gray(uint8_t value);
ColorRGBA color_gray_alpha(uint8_t value, uint8_t alpha);

// Create from packed integer (0xRRGGBBAA or 0xRRGGBB)
ColorRGBA color_from_int(uint32_t hex);
ColorRGBA color_from_int_rgb(uint32_t hex);

// Create from hex string ("#RGB", "#RGBA", "#RRGGBB", "#RRGGBBAA")
ColorRGBA color_from_hex(const char *hex);

// Create from HSV/HSL
ColorRGBA color_from_hsv(float h, float s, float v);
ColorRGBA color_from_hsl(float h, float s, float l);

/*==============================================================================
 * COLOR SPACE CONVERSIONS
 *============================================================================*/

// To/from normalized RGB (0.0-1.0)
ColorRGB01 color_to_rgb01(ColorRGBA c);
ColorRGBA01 color_to_rgba01(ColorRGBA c);
ColorRGBA color_from_rgb01(ColorRGB01 c);
ColorRGBA color_from_rgba01(ColorRGBA01 c);

// To/from HSV
ColorHSV color_to_hsv(ColorRGBA c);
ColorRGBA color_hsv_to_rgba(ColorHSV hsv);

// To/from HSL
ColorHSL color_to_hsl(ColorRGBA c);
ColorRGBA color_hsl_to_rgba(ColorHSL hsl);

// HSV <-> HSL
ColorHSL color_hsv_to_hsl(ColorHSV hsv);
ColorHSV color_hsl_to_hsv(ColorHSL hsl);

// To/from LAB (CIE L*a*b*)
ColorLAB color_to_lab(ColorRGBA c);
ColorRGBA color_lab_to_rgba(ColorLAB lab);

// To/from XYZ (CIE XYZ)
ColorXYZ color_to_xyz(ColorRGBA c);
ColorRGBA color_xyz_to_rgba(ColorXYZ xyz);

// To/from packed integer
uint32_t color_to_int(ColorRGBA c);
uint32_t color_to_int_rgb(ColorRGBA c);

// To hex string (writes to buffer, returns buffer)
char* color_to_hex(ColorRGBA c, char *buffer, int buffer_size);
char* color_to_hex_rgb(ColorRGBA c, char *buffer, int buffer_size);

/*==============================================================================
 * COLOR MANIPULATION
 *============================================================================*/

// Adjust components
ColorRGBA color_set_alpha(ColorRGBA c, uint8_t alpha);
ColorRGBA color_set_alpha_f(ColorRGBA c, float alpha);
ColorRGBA color_with_red(ColorRGBA c, uint8_t r);
ColorRGBA color_with_green(ColorRGBA c, uint8_t g);
ColorRGBA color_with_blue(ColorRGBA c, uint8_t b);

// Brightness/Contrast
ColorRGBA color_brighten(ColorRGBA c, float amount);      // amount: 0-1
ColorRGBA color_darken(ColorRGBA c, float amount);        // amount: 0-1
ColorRGBA color_contrast(ColorRGBA c, float amount);      // amount: -1 to 1
ColorRGBA color_saturate(ColorRGBA c, float amount);      // amount: 0-1 more, -1 to 0 less
ColorRGBA color_desaturate(ColorRGBA c, float amount);    // amount: 0-1

// Hue manipulation
ColorRGBA color_shift_hue(ColorRGBA c, float degrees);    // degrees: -360 to 360
ColorRGBA color_rotate_hue(ColorRGBA c, float degrees);   // Alias for shift_hue

// Special effects
ColorRGBA color_invert(ColorRGBA c);
ColorRGBA color_grayscale(ColorRGBA c);
ColorRGBA color_sepia(ColorRGBA c);
ColorRGBA color_tint(ColorRGBA c, ColorRGBA tint);

// Gamma correction
ColorRGBA color_gamma(ColorRGBA c, float gamma);
ColorRGBA color_linear_to_srgb(ColorRGBA c);
ColorRGBA color_srgb_to_linear(ColorRGBA c);

/*==============================================================================
 * COLOR BLENDING
 *============================================================================*/

// Interpolation
ColorRGBA color_lerp(ColorRGBA a, ColorRGBA b, float t);
ColorRGBA color_lerp_hsv(ColorRGBA a, ColorRGBA b, float t);
ColorRGBA color_lerp_hsl(ColorRGBA a, ColorRGBA b, float t);
ColorRGBA color_lerp_lab(ColorRGBA a, ColorRGBA b, float t);  // Perceptually uniform

// Blend modes (like Photoshop)
ColorRGBA color_blend(ColorRGBA base, ColorRGBA blend, BlendMode mode);
ColorRGBA color_blend_alpha(ColorRGBA base, ColorRGBA blend);  // Standard alpha compositing

// Mix multiple colors
ColorRGBA color_mix(const ColorRGBA *colors, const float *weights, int count);
ColorRGBA color_average(const ColorRGBA *colors, int count);

/*==============================================================================
 * COLOR ANALYSIS
 *============================================================================*/

// Get components
float color_get_luminance(ColorRGBA c);           // Perceived brightness (0-1)
float color_get_brightness(ColorRGBA c);          // Simple brightness (0-1)
float color_get_hue(ColorRGBA c);                 // Hue (0-360)
float color_get_saturation_hsv(ColorRGBA c);      // HSV saturation (0-1)
float color_get_saturation_hsl(ColorRGBA c);      // HSL saturation (0-1)

// Color comparison
float color_distance(ColorRGBA a, ColorRGBA b);         // Euclidean RGB distance
float color_distance_lab(ColorRGBA a, ColorRGBA b);     // Delta E (perceptual)
bool color_equals(ColorRGBA a, ColorRGBA b);
bool color_similar(ColorRGBA a, ColorRGBA b, float threshold);

// Contrast ratio (WCAG)
float color_contrast_ratio(ColorRGBA fg, ColorRGBA bg);
bool color_is_readable(ColorRGBA fg, ColorRGBA bg, float min_ratio);  // 4.5 for AA, 7 for AAA

// Color properties
bool color_is_light(ColorRGBA c);
bool color_is_dark(ColorRGBA c);
bool color_is_warm(ColorRGBA c);
bool color_is_cool(ColorRGBA c);

/*==============================================================================
 * COLOR HARMONIES
 *============================================================================*/

// Generate harmonious colors
void color_complementary(ColorRGBA c, ColorRGBA out[2]);
void color_analogous(ColorRGBA c, float angle, ColorRGBA out[3]);
void color_triadic(ColorRGBA c, ColorRGBA out[3]);
void color_tetradic(ColorRGBA c, ColorRGBA out[4]);
void color_split_complementary(ColorRGBA c, float angle, ColorRGBA out[3]);
void color_square(ColorRGBA c, ColorRGBA out[4]);

// Generate shades/tints
void color_shades(ColorRGBA c, int count, ColorRGBA *out);    // Darker versions
void color_tints(ColorRGBA c, int count, ColorRGBA *out);     // Lighter versions
void color_tones(ColorRGBA c, int count, ColorRGBA *out);     // Gray mixed

/*==============================================================================
 * GRADIENTS
 *============================================================================*/

typedef struct ColorGradient {
    ColorRGBA *colors;
    float *positions;
    int count;
    int capacity;
} ColorGradient;

// Create/destroy gradients
ColorGradient* gradient_create(int initial_capacity);
void gradient_destroy(ColorGradient *gradient);

// Add color stops
void gradient_add_stop(ColorGradient *gradient, float position, ColorRGBA color);
void gradient_clear(ColorGradient *gradient);

// Sample gradient
ColorRGBA gradient_sample(const ColorGradient *gradient, float t);
ColorRGBA gradient_sample_hsv(const ColorGradient *gradient, float t);

// Built-in gradients
ColorRGBA gradient_rainbow(float t);
ColorRGBA gradient_heat(float t);
ColorRGBA gradient_cool(float t);
ColorRGBA gradient_grayscale(float t);

/*==============================================================================
 * PREDEFINED COLORS
 *============================================================================*/

// Basic colors
extern const ColorRGBA COLOR_WHITE;
extern const ColorRGBA COLOR_BLACK;
extern const ColorRGBA COLOR_RED;
extern const ColorRGBA COLOR_GREEN;
extern const ColorRGBA COLOR_BLUE;
extern const ColorRGBA COLOR_YELLOW;
extern const ColorRGBA COLOR_CYAN;
extern const ColorRGBA COLOR_MAGENTA;
extern const ColorRGBA COLOR_ORANGE;
extern const ColorRGBA COLOR_PINK;
extern const ColorRGBA COLOR_PURPLE;
extern const ColorRGBA COLOR_BROWN;
extern const ColorRGBA COLOR_GRAY;
extern const ColorRGBA COLOR_LIGHT_GRAY;
extern const ColorRGBA COLOR_DARK_GRAY;
extern const ColorRGBA COLOR_TRANSPARENT;

// Material Design colors (primary)
extern const ColorRGBA COLOR_MD_RED;
extern const ColorRGBA COLOR_MD_PINK;
extern const ColorRGBA COLOR_MD_PURPLE;
extern const ColorRGBA COLOR_MD_DEEP_PURPLE;
extern const ColorRGBA COLOR_MD_INDIGO;
extern const ColorRGBA COLOR_MD_BLUE;
extern const ColorRGBA COLOR_MD_LIGHT_BLUE;
extern const ColorRGBA COLOR_MD_CYAN;
extern const ColorRGBA COLOR_MD_TEAL;
extern const ColorRGBA COLOR_MD_GREEN;
extern const ColorRGBA COLOR_MD_LIGHT_GREEN;
extern const ColorRGBA COLOR_MD_LIME;
extern const ColorRGBA COLOR_MD_YELLOW;
extern const ColorRGBA COLOR_MD_AMBER;
extern const ColorRGBA COLOR_MD_ORANGE;
extern const ColorRGBA COLOR_MD_DEEP_ORANGE;

#ifdef __cplusplus
}
#endif

/*==============================================================================
 * IMPLEMENTATION
 *============================================================================*/

#ifdef COLOR_UTILS_IMPLEMENTATION

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <ctype.h>

/*------------------------------------------------------------------------------
 * PREDEFINED COLORS
 *----------------------------------------------------------------------------*/

const ColorRGBA COLOR_WHITE       = { 255, 255, 255, 255 };
const ColorRGBA COLOR_BLACK       = { 0, 0, 0, 255 };
const ColorRGBA COLOR_RED         = { 255, 0, 0, 255 };
const ColorRGBA COLOR_GREEN       = { 0, 255, 0, 255 };
const ColorRGBA COLOR_BLUE        = { 0, 0, 255, 255 };
const ColorRGBA COLOR_YELLOW      = { 255, 255, 0, 255 };
const ColorRGBA COLOR_CYAN        = { 0, 255, 255, 255 };
const ColorRGBA COLOR_MAGENTA     = { 255, 0, 255, 255 };
const ColorRGBA COLOR_ORANGE      = { 255, 165, 0, 255 };
const ColorRGBA COLOR_PINK        = { 255, 192, 203, 255 };
const ColorRGBA COLOR_PURPLE      = { 128, 0, 128, 255 };
const ColorRGBA COLOR_BROWN       = { 139, 69, 19, 255 };
const ColorRGBA COLOR_GRAY        = { 128, 128, 128, 255 };
const ColorRGBA COLOR_LIGHT_GRAY  = { 192, 192, 192, 255 };
const ColorRGBA COLOR_DARK_GRAY   = { 64, 64, 64, 255 };
const ColorRGBA COLOR_TRANSPARENT = { 0, 0, 0, 0 };

// Material Design colors
const ColorRGBA COLOR_MD_RED         = { 244, 67, 54, 255 };
const ColorRGBA COLOR_MD_PINK        = { 233, 30, 99, 255 };
const ColorRGBA COLOR_MD_PURPLE      = { 156, 39, 176, 255 };
const ColorRGBA COLOR_MD_DEEP_PURPLE = { 103, 58, 183, 255 };
const ColorRGBA COLOR_MD_INDIGO      = { 63, 81, 181, 255 };
const ColorRGBA COLOR_MD_BLUE        = { 33, 150, 243, 255 };
const ColorRGBA COLOR_MD_LIGHT_BLUE  = { 3, 169, 244, 255 };
const ColorRGBA COLOR_MD_CYAN        = { 0, 188, 212, 255 };
const ColorRGBA COLOR_MD_TEAL        = { 0, 150, 136, 255 };
const ColorRGBA COLOR_MD_GREEN       = { 76, 175, 80, 255 };
const ColorRGBA COLOR_MD_LIGHT_GREEN = { 139, 195, 74, 255 };
const ColorRGBA COLOR_MD_LIME        = { 205, 220, 57, 255 };
const ColorRGBA COLOR_MD_YELLOW      = { 255, 235, 59, 255 };
const ColorRGBA COLOR_MD_AMBER       = { 255, 193, 7, 255 };
const ColorRGBA COLOR_MD_ORANGE      = { 255, 152, 0, 255 };
const ColorRGBA COLOR_MD_DEEP_ORANGE = { 255, 87, 34, 255 };

/*------------------------------------------------------------------------------
 * HELPER FUNCTIONS
 *----------------------------------------------------------------------------*/

static float clampf(float v, float min, float max) {
    return v < min ? min : (v > max ? max : v);
}

static uint8_t clamp8(int v) {
    return v < 0 ? 0 : (v > 255 ? 255 : (uint8_t)v);
}

static int hex_digit(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return 0;
}

/*------------------------------------------------------------------------------
 * COLOR CONSTRUCTORS IMPLEMENTATION
 *----------------------------------------------------------------------------*/

ColorRGBA color_rgba(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    return (ColorRGBA){ r, g, b, a };
}

ColorRGBA color_rgb(uint8_t r, uint8_t g, uint8_t b) {
    return (ColorRGBA){ r, g, b, 255 };
}

ColorRGBA color_gray(uint8_t value) {
    return (ColorRGBA){ value, value, value, 255 };
}

ColorRGBA color_gray_alpha(uint8_t value, uint8_t alpha) {
    return (ColorRGBA){ value, value, value, alpha };
}

ColorRGBA color_from_int(uint32_t hex) {
    return (ColorRGBA){
        (hex >> 24) & 0xFF,
        (hex >> 16) & 0xFF,
        (hex >> 8) & 0xFF,
        hex & 0xFF
    };
}

ColorRGBA color_from_int_rgb(uint32_t hex) {
    return (ColorRGBA){
        (hex >> 16) & 0xFF,
        (hex >> 8) & 0xFF,
        hex & 0xFF,
        255
    };
}

ColorRGBA color_from_hex(const char *hex) {
    if (!hex) return COLOR_BLACK;

    // Skip '#' if present
    if (*hex == '#') hex++;

    size_t len = strlen(hex);
    ColorRGBA c = COLOR_BLACK;

    if (len == 3) {
        // #RGB
        c.r = hex_digit(hex[0]) * 17;
        c.g = hex_digit(hex[1]) * 17;
        c.b = hex_digit(hex[2]) * 17;
        c.a = 255;
    } else if (len == 4) {
        // #RGBA
        c.r = hex_digit(hex[0]) * 17;
        c.g = hex_digit(hex[1]) * 17;
        c.b = hex_digit(hex[2]) * 17;
        c.a = hex_digit(hex[3]) * 17;
    } else if (len == 6) {
        // #RRGGBB
        c.r = hex_digit(hex[0]) * 16 + hex_digit(hex[1]);
        c.g = hex_digit(hex[2]) * 16 + hex_digit(hex[3]);
        c.b = hex_digit(hex[4]) * 16 + hex_digit(hex[5]);
        c.a = 255;
    } else if (len == 8) {
        // #RRGGBBAA
        c.r = hex_digit(hex[0]) * 16 + hex_digit(hex[1]);
        c.g = hex_digit(hex[2]) * 16 + hex_digit(hex[3]);
        c.b = hex_digit(hex[4]) * 16 + hex_digit(hex[5]);
        c.a = hex_digit(hex[6]) * 16 + hex_digit(hex[7]);
    }

    return c;
}

ColorRGBA color_from_hsv(float h, float s, float v) {
    ColorHSV hsv = { h, s, v };
    return color_hsv_to_rgba(hsv);
}

ColorRGBA color_from_hsl(float h, float s, float l) {
    ColorHSL hsl = { h, s, l };
    return color_hsl_to_rgba(hsl);
}

/*------------------------------------------------------------------------------
 * COLOR SPACE CONVERSIONS IMPLEMENTATION
 *----------------------------------------------------------------------------*/

ColorRGB01 color_to_rgb01(ColorRGBA c) {
    return (ColorRGB01){
        c.r / 255.0f,
        c.g / 255.0f,
        c.b / 255.0f
    };
}

ColorRGBA01 color_to_rgba01(ColorRGBA c) {
    return (ColorRGBA01){
        c.r / 255.0f,
        c.g / 255.0f,
        c.b / 255.0f,
        c.a / 255.0f
    };
}

ColorRGBA color_from_rgb01(ColorRGB01 c) {
    return (ColorRGBA){
        clamp8((int)(c.r * 255.0f + 0.5f)),
        clamp8((int)(c.g * 255.0f + 0.5f)),
        clamp8((int)(c.b * 255.0f + 0.5f)),
        255
    };
}

ColorRGBA color_from_rgba01(ColorRGBA01 c) {
    return (ColorRGBA){
        clamp8((int)(c.r * 255.0f + 0.5f)),
        clamp8((int)(c.g * 255.0f + 0.5f)),
        clamp8((int)(c.b * 255.0f + 0.5f)),
        clamp8((int)(c.a * 255.0f + 0.5f))
    };
}

ColorHSV color_to_hsv(ColorRGBA c) {
    float r = c.r / 255.0f;
    float g = c.g / 255.0f;
    float b = c.b / 255.0f;

    float max = fmaxf(fmaxf(r, g), b);
    float min = fminf(fminf(r, g), b);
    float delta = max - min;

    ColorHSV hsv;
    hsv.v = max;

    if (delta < 0.00001f) {
        hsv.s = 0.0f;
        hsv.h = 0.0f;
    } else {
        hsv.s = delta / max;

        if (r >= max) {
            hsv.h = (g - b) / delta;
        } else if (g >= max) {
            hsv.h = 2.0f + (b - r) / delta;
        } else {
            hsv.h = 4.0f + (r - g) / delta;
        }

        hsv.h *= 60.0f;
        if (hsv.h < 0.0f) hsv.h += 360.0f;
    }

    return hsv;
}

ColorRGBA color_hsv_to_rgba(ColorHSV hsv) {
    float h = fmodf(hsv.h, 360.0f);
    if (h < 0) h += 360.0f;
    float s = clampf(hsv.s, 0.0f, 1.0f);
    float v = clampf(hsv.v, 0.0f, 1.0f);

    float c = v * s;
    float x = c * (1.0f - fabsf(fmodf(h / 60.0f, 2.0f) - 1.0f));
    float m = v - c;

    float r, g, b;
    if (h < 60.0f)       { r = c; g = x; b = 0; }
    else if (h < 120.0f) { r = x; g = c; b = 0; }
    else if (h < 180.0f) { r = 0; g = c; b = x; }
    else if (h < 240.0f) { r = 0; g = x; b = c; }
    else if (h < 300.0f) { r = x; g = 0; b = c; }
    else                 { r = c; g = 0; b = x; }

    return (ColorRGBA){
        clamp8((int)((r + m) * 255.0f + 0.5f)),
        clamp8((int)((g + m) * 255.0f + 0.5f)),
        clamp8((int)((b + m) * 255.0f + 0.5f)),
        255
    };
}

ColorHSL color_to_hsl(ColorRGBA c) {
    float r = c.r / 255.0f;
    float g = c.g / 255.0f;
    float b = c.b / 255.0f;

    float max = fmaxf(fmaxf(r, g), b);
    float min = fminf(fminf(r, g), b);
    float delta = max - min;

    ColorHSL hsl;
    hsl.l = (max + min) / 2.0f;

    if (delta < 0.00001f) {
        hsl.h = 0.0f;
        hsl.s = 0.0f;
    } else {
        hsl.s = delta / (1.0f - fabsf(2.0f * hsl.l - 1.0f));

        if (max == r) {
            hsl.h = fmodf((g - b) / delta, 6.0f);
        } else if (max == g) {
            hsl.h = (b - r) / delta + 2.0f;
        } else {
            hsl.h = (r - g) / delta + 4.0f;
        }

        hsl.h *= 60.0f;
        if (hsl.h < 0.0f) hsl.h += 360.0f;
    }

    return hsl;
}

ColorRGBA color_hsl_to_rgba(ColorHSL hsl) {
    float h = fmodf(hsl.h, 360.0f);
    if (h < 0) h += 360.0f;
    float s = clampf(hsl.s, 0.0f, 1.0f);
    float l = clampf(hsl.l, 0.0f, 1.0f);

    float c = (1.0f - fabsf(2.0f * l - 1.0f)) * s;
    float x = c * (1.0f - fabsf(fmodf(h / 60.0f, 2.0f) - 1.0f));
    float m = l - c / 2.0f;

    float r, g, b;
    if (h < 60.0f)       { r = c; g = x; b = 0; }
    else if (h < 120.0f) { r = x; g = c; b = 0; }
    else if (h < 180.0f) { r = 0; g = c; b = x; }
    else if (h < 240.0f) { r = 0; g = x; b = c; }
    else if (h < 300.0f) { r = x; g = 0; b = c; }
    else                 { r = c; g = 0; b = x; }

    return (ColorRGBA){
        clamp8((int)((r + m) * 255.0f + 0.5f)),
        clamp8((int)((g + m) * 255.0f + 0.5f)),
        clamp8((int)((b + m) * 255.0f + 0.5f)),
        255
    };
}

ColorHSL color_hsv_to_hsl(ColorHSV hsv) {
    float l = hsv.v * (1.0f - hsv.s / 2.0f);
    float s = 0.0f;

    if (l > 0.0f && l < 1.0f) {
        s = (hsv.v - l) / fminf(l, 1.0f - l);
    }

    return (ColorHSL){ hsv.h, s, l };
}

ColorHSV color_hsl_to_hsv(ColorHSL hsl) {
    float v = hsl.l + hsl.s * fminf(hsl.l, 1.0f - hsl.l);
    float s = 0.0f;

    if (v > 0.0f) {
        s = 2.0f * (1.0f - hsl.l / v);
    }

    return (ColorHSV){ hsl.h, s, v };
}

// XYZ conversions
ColorXYZ color_to_xyz(ColorRGBA c) {
    float r = c.r / 255.0f;
    float g = c.g / 255.0f;
    float b = c.b / 255.0f;

    // sRGB to linear RGB
    r = (r > 0.04045f) ? powf((r + 0.055f) / 1.055f, 2.4f) : r / 12.92f;
    g = (g > 0.04045f) ? powf((g + 0.055f) / 1.055f, 2.4f) : g / 12.92f;
    b = (b > 0.04045f) ? powf((b + 0.055f) / 1.055f, 2.4f) : b / 12.92f;

    // Linear RGB to XYZ (D65 illuminant)
    return (ColorXYZ){
        r * 0.4124564f + g * 0.3575761f + b * 0.1804375f,
        r * 0.2126729f + g * 0.7151522f + b * 0.0721750f,
        r * 0.0193339f + g * 0.1191920f + b * 0.9503041f
    };
}

ColorRGBA color_xyz_to_rgba(ColorXYZ xyz) {
    // XYZ to linear RGB
    float r = xyz.x *  3.2404542f + xyz.y * -1.5371385f + xyz.z * -0.4985314f;
    float g = xyz.x * -0.9692660f + xyz.y *  1.8760108f + xyz.z *  0.0415560f;
    float b = xyz.x *  0.0556434f + xyz.y * -0.2040259f + xyz.z *  1.0572252f;

    // Linear RGB to sRGB
    r = (r > 0.0031308f) ? 1.055f * powf(r, 1.0f / 2.4f) - 0.055f : 12.92f * r;
    g = (g > 0.0031308f) ? 1.055f * powf(g, 1.0f / 2.4f) - 0.055f : 12.92f * g;
    b = (b > 0.0031308f) ? 1.055f * powf(b, 1.0f / 2.4f) - 0.055f : 12.92f * b;

    return (ColorRGBA){
        clamp8((int)(r * 255.0f + 0.5f)),
        clamp8((int)(g * 255.0f + 0.5f)),
        clamp8((int)(b * 255.0f + 0.5f)),
        255
    };
}

ColorLAB color_to_lab(ColorRGBA c) {
    ColorXYZ xyz = color_to_xyz(c);

    // Reference white (D65)
    float xn = 0.95047f, yn = 1.0f, zn = 1.08883f;

    float fx = xyz.x / xn;
    float fy = xyz.y / yn;
    float fz = xyz.z / zn;

    float eps = 0.008856f;
    float k = 903.3f;

    fx = (fx > eps) ? cbrtf(fx) : (k * fx + 16.0f) / 116.0f;
    fy = (fy > eps) ? cbrtf(fy) : (k * fy + 16.0f) / 116.0f;
    fz = (fz > eps) ? cbrtf(fz) : (k * fz + 16.0f) / 116.0f;

    return (ColorLAB){
        116.0f * fy - 16.0f,
        500.0f * (fx - fy),
        200.0f * (fy - fz)
    };
}

ColorRGBA color_lab_to_rgba(ColorLAB lab) {
    float fy = (lab.l + 16.0f) / 116.0f;
    float fx = lab.a / 500.0f + fy;
    float fz = fy - lab.b / 200.0f;

    float eps = 0.008856f;
    float k = 903.3f;

    float xr = (fx * fx * fx > eps) ? fx * fx * fx : (116.0f * fx - 16.0f) / k;
    float yr = (lab.l > k * eps) ? powf((lab.l + 16.0f) / 116.0f, 3.0f) : lab.l / k;
    float zr = (fz * fz * fz > eps) ? fz * fz * fz : (116.0f * fz - 16.0f) / k;

    // Reference white (D65)
    ColorXYZ xyz = {
        xr * 0.95047f,
        yr * 1.0f,
        zr * 1.08883f
    };

    return color_xyz_to_rgba(xyz);
}

uint32_t color_to_int(ColorRGBA c) {
    return ((uint32_t)c.r << 24) | ((uint32_t)c.g << 16) | ((uint32_t)c.b << 8) | c.a;
}

uint32_t color_to_int_rgb(ColorRGBA c) {
    return ((uint32_t)c.r << 16) | ((uint32_t)c.g << 8) | c.b;
}

char* color_to_hex(ColorRGBA c, char *buffer, int buffer_size) {
    if (buffer && buffer_size >= 10) {
        snprintf(buffer, buffer_size, "#%02X%02X%02X%02X", c.r, c.g, c.b, c.a);
    }
    return buffer;
}

char* color_to_hex_rgb(ColorRGBA c, char *buffer, int buffer_size) {
    if (buffer && buffer_size >= 8) {
        snprintf(buffer, buffer_size, "#%02X%02X%02X", c.r, c.g, c.b);
    }
    return buffer;
}

/*------------------------------------------------------------------------------
 * COLOR MANIPULATION IMPLEMENTATION
 *----------------------------------------------------------------------------*/

ColorRGBA color_set_alpha(ColorRGBA c, uint8_t alpha) {
    c.a = alpha;
    return c;
}

ColorRGBA color_set_alpha_f(ColorRGBA c, float alpha) {
    c.a = clamp8((int)(alpha * 255.0f));
    return c;
}

ColorRGBA color_with_red(ColorRGBA c, uint8_t r) { c.r = r; return c; }
ColorRGBA color_with_green(ColorRGBA c, uint8_t g) { c.g = g; return c; }
ColorRGBA color_with_blue(ColorRGBA c, uint8_t b) { c.b = b; return c; }

ColorRGBA color_brighten(ColorRGBA c, float amount) {
    ColorHSL hsl = color_to_hsl(c);
    hsl.l = clampf(hsl.l + amount * (1.0f - hsl.l), 0.0f, 1.0f);
    ColorRGBA result = color_hsl_to_rgba(hsl);
    result.a = c.a;
    return result;
}

ColorRGBA color_darken(ColorRGBA c, float amount) {
    ColorHSL hsl = color_to_hsl(c);
    hsl.l = clampf(hsl.l * (1.0f - amount), 0.0f, 1.0f);
    ColorRGBA result = color_hsl_to_rgba(hsl);
    result.a = c.a;
    return result;
}

ColorRGBA color_contrast(ColorRGBA c, float amount) {
    float factor = (1.0f + amount);
    return (ColorRGBA){
        clamp8((int)((((c.r / 255.0f) - 0.5f) * factor + 0.5f) * 255.0f)),
        clamp8((int)((((c.g / 255.0f) - 0.5f) * factor + 0.5f) * 255.0f)),
        clamp8((int)((((c.b / 255.0f) - 0.5f) * factor + 0.5f) * 255.0f)),
        c.a
    };
}

ColorRGBA color_saturate(ColorRGBA c, float amount) {
    ColorHSL hsl = color_to_hsl(c);
    hsl.s = clampf(hsl.s + amount * (1.0f - hsl.s), 0.0f, 1.0f);
    ColorRGBA result = color_hsl_to_rgba(hsl);
    result.a = c.a;
    return result;
}

ColorRGBA color_desaturate(ColorRGBA c, float amount) {
    ColorHSL hsl = color_to_hsl(c);
    hsl.s = clampf(hsl.s * (1.0f - amount), 0.0f, 1.0f);
    ColorRGBA result = color_hsl_to_rgba(hsl);
    result.a = c.a;
    return result;
}

ColorRGBA color_shift_hue(ColorRGBA c, float degrees) {
    ColorHSV hsv = color_to_hsv(c);
    hsv.h = fmodf(hsv.h + degrees, 360.0f);
    if (hsv.h < 0) hsv.h += 360.0f;
    ColorRGBA result = color_hsv_to_rgba(hsv);
    result.a = c.a;
    return result;
}

ColorRGBA color_rotate_hue(ColorRGBA c, float degrees) {
    return color_shift_hue(c, degrees);
}

ColorRGBA color_invert(ColorRGBA c) {
    return (ColorRGBA){ 255 - c.r, 255 - c.g, 255 - c.b, c.a };
}

ColorRGBA color_grayscale(ColorRGBA c) {
    uint8_t gray = (uint8_t)(0.299f * c.r + 0.587f * c.g + 0.114f * c.b);
    return (ColorRGBA){ gray, gray, gray, c.a };
}

ColorRGBA color_sepia(ColorRGBA c) {
    return (ColorRGBA){
        clamp8((int)(c.r * 0.393f + c.g * 0.769f + c.b * 0.189f)),
        clamp8((int)(c.r * 0.349f + c.g * 0.686f + c.b * 0.168f)),
        clamp8((int)(c.r * 0.272f + c.g * 0.534f + c.b * 0.131f)),
        c.a
    };
}

ColorRGBA color_tint(ColorRGBA c, ColorRGBA tint) {
    return (ColorRGBA){
        (uint8_t)(c.r * tint.r / 255),
        (uint8_t)(c.g * tint.g / 255),
        (uint8_t)(c.b * tint.b / 255),
        (uint8_t)(c.a * tint.a / 255)
    };
}

ColorRGBA color_gamma(ColorRGBA c, float gamma) {
    float inv_gamma = 1.0f / gamma;
    return (ColorRGBA){
        clamp8((int)(powf(c.r / 255.0f, inv_gamma) * 255.0f)),
        clamp8((int)(powf(c.g / 255.0f, inv_gamma) * 255.0f)),
        clamp8((int)(powf(c.b / 255.0f, inv_gamma) * 255.0f)),
        c.a
    };
}

ColorRGBA color_linear_to_srgb(ColorRGBA c) {
    float r = c.r / 255.0f;
    float g = c.g / 255.0f;
    float b = c.b / 255.0f;

    r = (r <= 0.0031308f) ? r * 12.92f : 1.055f * powf(r, 1.0f / 2.4f) - 0.055f;
    g = (g <= 0.0031308f) ? g * 12.92f : 1.055f * powf(g, 1.0f / 2.4f) - 0.055f;
    b = (b <= 0.0031308f) ? b * 12.92f : 1.055f * powf(b, 1.0f / 2.4f) - 0.055f;

    return (ColorRGBA){
        clamp8((int)(r * 255.0f)),
        clamp8((int)(g * 255.0f)),
        clamp8((int)(b * 255.0f)),
        c.a
    };
}

ColorRGBA color_srgb_to_linear(ColorRGBA c) {
    float r = c.r / 255.0f;
    float g = c.g / 255.0f;
    float b = c.b / 255.0f;

    r = (r <= 0.04045f) ? r / 12.92f : powf((r + 0.055f) / 1.055f, 2.4f);
    g = (g <= 0.04045f) ? g / 12.92f : powf((g + 0.055f) / 1.055f, 2.4f);
    b = (b <= 0.04045f) ? b / 12.92f : powf((b + 0.055f) / 1.055f, 2.4f);

    return (ColorRGBA){
        clamp8((int)(r * 255.0f)),
        clamp8((int)(g * 255.0f)),
        clamp8((int)(b * 255.0f)),
        c.a
    };
}

/*------------------------------------------------------------------------------
 * COLOR BLENDING IMPLEMENTATION
 *----------------------------------------------------------------------------*/

ColorRGBA color_lerp(ColorRGBA a, ColorRGBA b, float t) {
    t = clampf(t, 0.0f, 1.0f);
    return (ColorRGBA){
        clamp8((int)(a.r + (b.r - a.r) * t)),
        clamp8((int)(a.g + (b.g - a.g) * t)),
        clamp8((int)(a.b + (b.b - a.b) * t)),
        clamp8((int)(a.a + (b.a - a.a) * t))
    };
}

ColorRGBA color_lerp_hsv(ColorRGBA a, ColorRGBA b, float t) {
    ColorHSV hsv_a = color_to_hsv(a);
    ColorHSV hsv_b = color_to_hsv(b);

    // Handle hue wraparound
    float h_diff = hsv_b.h - hsv_a.h;
    if (h_diff > 180.0f) h_diff -= 360.0f;
    if (h_diff < -180.0f) h_diff += 360.0f;

    ColorHSV result = {
        fmodf(hsv_a.h + h_diff * t + 360.0f, 360.0f),
        hsv_a.s + (hsv_b.s - hsv_a.s) * t,
        hsv_a.v + (hsv_b.v - hsv_a.v) * t
    };

    ColorRGBA c = color_hsv_to_rgba(result);
    c.a = clamp8((int)(a.a + (b.a - a.a) * t));
    return c;
}

ColorRGBA color_lerp_hsl(ColorRGBA a, ColorRGBA b, float t) {
    ColorHSL hsl_a = color_to_hsl(a);
    ColorHSL hsl_b = color_to_hsl(b);

    float h_diff = hsl_b.h - hsl_a.h;
    if (h_diff > 180.0f) h_diff -= 360.0f;
    if (h_diff < -180.0f) h_diff += 360.0f;

    ColorHSL result = {
        fmodf(hsl_a.h + h_diff * t + 360.0f, 360.0f),
        hsl_a.s + (hsl_b.s - hsl_a.s) * t,
        hsl_a.l + (hsl_b.l - hsl_a.l) * t
    };

    ColorRGBA c = color_hsl_to_rgba(result);
    c.a = clamp8((int)(a.a + (b.a - a.a) * t));
    return c;
}

ColorRGBA color_lerp_lab(ColorRGBA a, ColorRGBA b, float t) {
    ColorLAB lab_a = color_to_lab(a);
    ColorLAB lab_b = color_to_lab(b);

    ColorLAB result = {
        lab_a.l + (lab_b.l - lab_a.l) * t,
        lab_a.a + (lab_b.a - lab_a.a) * t,
        lab_a.b + (lab_b.b - lab_a.b) * t
    };

    ColorRGBA c = color_lab_to_rgba(result);
    c.a = clamp8((int)(a.a + (b.a - a.a) * t));
    return c;
}

static float blend_channel(float base, float blend, BlendMode mode) {
    switch (mode) {
        case BLEND_MULTIPLY:    return base * blend;
        case BLEND_SCREEN:      return 1.0f - (1.0f - base) * (1.0f - blend);
        case BLEND_OVERLAY:     return base < 0.5f ? 2.0f * base * blend : 1.0f - 2.0f * (1.0f - base) * (1.0f - blend);
        case BLEND_DARKEN:      return fminf(base, blend);
        case BLEND_LIGHTEN:     return fmaxf(base, blend);
        case BLEND_COLOR_DODGE: return blend >= 1.0f ? 1.0f : fminf(1.0f, base / (1.0f - blend));
        case BLEND_COLOR_BURN:  return blend <= 0.0f ? 0.0f : fmaxf(0.0f, 1.0f - (1.0f - base) / blend);
        case BLEND_HARD_LIGHT:  return blend < 0.5f ? 2.0f * base * blend : 1.0f - 2.0f * (1.0f - base) * (1.0f - blend);
        case BLEND_SOFT_LIGHT:  return blend < 0.5f ? base - (1.0f - 2.0f * blend) * base * (1.0f - base) : base + (2.0f * blend - 1.0f) * (sqrtf(base) - base);
        case BLEND_DIFFERENCE:  return fabsf(base - blend);
        case BLEND_EXCLUSION:   return base + blend - 2.0f * base * blend;
        case BLEND_ADD:         return fminf(1.0f, base + blend);
        case BLEND_SUBTRACT:    return fmaxf(0.0f, base - blend);
        default:                return blend;
    }
}

ColorRGBA color_blend(ColorRGBA base, ColorRGBA blend_color, BlendMode mode) {
    float r = blend_channel(base.r / 255.0f, blend_color.r / 255.0f, mode);
    float g = blend_channel(base.g / 255.0f, blend_color.g / 255.0f, mode);
    float b = blend_channel(base.b / 255.0f, blend_color.b / 255.0f, mode);

    return (ColorRGBA){
        clamp8((int)(r * 255.0f)),
        clamp8((int)(g * 255.0f)),
        clamp8((int)(b * 255.0f)),
        base.a
    };
}

ColorRGBA color_blend_alpha(ColorRGBA base, ColorRGBA blend_color) {
    float alpha = blend_color.a / 255.0f;
    float inv_alpha = 1.0f - alpha;

    return (ColorRGBA){
        clamp8((int)(blend_color.r * alpha + base.r * inv_alpha)),
        clamp8((int)(blend_color.g * alpha + base.g * inv_alpha)),
        clamp8((int)(blend_color.b * alpha + base.b * inv_alpha)),
        clamp8((int)(blend_color.a + base.a * inv_alpha))
    };
}

ColorRGBA color_mix(const ColorRGBA *colors, const float *weights, int count) {
    if (!colors || !weights || count <= 0) return COLOR_BLACK;

    float r = 0, g = 0, b = 0, a = 0;
    float total_weight = 0;

    for (int i = 0; i < count; i++) {
        r += colors[i].r * weights[i];
        g += colors[i].g * weights[i];
        b += colors[i].b * weights[i];
        a += colors[i].a * weights[i];
        total_weight += weights[i];
    }

    if (total_weight > 0) {
        r /= total_weight;
        g /= total_weight;
        b /= total_weight;
        a /= total_weight;
    }

    return (ColorRGBA){
        clamp8((int)r),
        clamp8((int)g),
        clamp8((int)b),
        clamp8((int)a)
    };
}

ColorRGBA color_average(const ColorRGBA *colors, int count) {
    if (!colors || count <= 0) return COLOR_BLACK;

    int r = 0, g = 0, b = 0, a = 0;

    for (int i = 0; i < count; i++) {
        r += colors[i].r;
        g += colors[i].g;
        b += colors[i].b;
        a += colors[i].a;
    }

    return (ColorRGBA){
        (uint8_t)(r / count),
        (uint8_t)(g / count),
        (uint8_t)(b / count),
        (uint8_t)(a / count)
    };
}

/*------------------------------------------------------------------------------
 * COLOR ANALYSIS IMPLEMENTATION
 *----------------------------------------------------------------------------*/

float color_get_luminance(ColorRGBA c) {
    float r = c.r / 255.0f;
    float g = c.g / 255.0f;
    float b = c.b / 255.0f;

    // sRGB to linear
    r = (r <= 0.04045f) ? r / 12.92f : powf((r + 0.055f) / 1.055f, 2.4f);
    g = (g <= 0.04045f) ? g / 12.92f : powf((g + 0.055f) / 1.055f, 2.4f);
    b = (b <= 0.04045f) ? b / 12.92f : powf((b + 0.055f) / 1.055f, 2.4f);

    return 0.2126f * r + 0.7152f * g + 0.0722f * b;
}

float color_get_brightness(ColorRGBA c) {
    return (0.299f * c.r + 0.587f * c.g + 0.114f * c.b) / 255.0f;
}

float color_get_hue(ColorRGBA c) {
    return color_to_hsv(c).h;
}

float color_get_saturation_hsv(ColorRGBA c) {
    return color_to_hsv(c).s;
}

float color_get_saturation_hsl(ColorRGBA c) {
    return color_to_hsl(c).s;
}

float color_distance(ColorRGBA a, ColorRGBA b) {
    float dr = (float)(a.r - b.r);
    float dg = (float)(a.g - b.g);
    float db = (float)(a.b - b.b);
    return sqrtf(dr * dr + dg * dg + db * db);
}

float color_distance_lab(ColorRGBA a, ColorRGBA b) {
    ColorLAB lab_a = color_to_lab(a);
    ColorLAB lab_b = color_to_lab(b);

    float dl = lab_a.l - lab_b.l;
    float da = lab_a.a - lab_b.a;
    float db = lab_a.b - lab_b.b;

    return sqrtf(dl * dl + da * da + db * db);
}

bool color_equals(ColorRGBA a, ColorRGBA b) {
    return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a;
}

bool color_similar(ColorRGBA a, ColorRGBA b, float threshold) {
    return color_distance(a, b) <= threshold;
}

float color_contrast_ratio(ColorRGBA fg, ColorRGBA bg) {
    float l1 = color_get_luminance(fg);
    float l2 = color_get_luminance(bg);

    float lighter = fmaxf(l1, l2);
    float darker = fminf(l1, l2);

    return (lighter + 0.05f) / (darker + 0.05f);
}

bool color_is_readable(ColorRGBA fg, ColorRGBA bg, float min_ratio) {
    return color_contrast_ratio(fg, bg) >= min_ratio;
}

bool color_is_light(ColorRGBA c) {
    return color_get_luminance(c) > 0.5f;
}

bool color_is_dark(ColorRGBA c) {
    return color_get_luminance(c) <= 0.5f;
}

bool color_is_warm(ColorRGBA c) {
    float hue = color_get_hue(c);
    return hue <= 60.0f || hue >= 300.0f;
}

bool color_is_cool(ColorRGBA c) {
    return !color_is_warm(c);
}

/*------------------------------------------------------------------------------
 * COLOR HARMONIES IMPLEMENTATION
 *----------------------------------------------------------------------------*/

void color_complementary(ColorRGBA c, ColorRGBA out[2]) {
    out[0] = c;
    out[1] = color_shift_hue(c, 180.0f);
}

void color_analogous(ColorRGBA c, float angle, ColorRGBA out[3]) {
    out[0] = color_shift_hue(c, -angle);
    out[1] = c;
    out[2] = color_shift_hue(c, angle);
}

void color_triadic(ColorRGBA c, ColorRGBA out[3]) {
    out[0] = c;
    out[1] = color_shift_hue(c, 120.0f);
    out[2] = color_shift_hue(c, 240.0f);
}

void color_tetradic(ColorRGBA c, ColorRGBA out[4]) {
    out[0] = c;
    out[1] = color_shift_hue(c, 90.0f);
    out[2] = color_shift_hue(c, 180.0f);
    out[3] = color_shift_hue(c, 270.0f);
}

void color_split_complementary(ColorRGBA c, float angle, ColorRGBA out[3]) {
    out[0] = c;
    out[1] = color_shift_hue(c, 180.0f - angle);
    out[2] = color_shift_hue(c, 180.0f + angle);
}

void color_square(ColorRGBA c, ColorRGBA out[4]) {
    color_tetradic(c, out);
}

void color_shades(ColorRGBA c, int count, ColorRGBA *out) {
    for (int i = 0; i < count; i++) {
        float t = (float)i / (float)(count - 1);
        out[i] = color_darken(c, t);
    }
}

void color_tints(ColorRGBA c, int count, ColorRGBA *out) {
    for (int i = 0; i < count; i++) {
        float t = (float)i / (float)(count - 1);
        out[i] = color_brighten(c, t);
    }
}

void color_tones(ColorRGBA c, int count, ColorRGBA *out) {
    for (int i = 0; i < count; i++) {
        float t = (float)i / (float)(count - 1);
        out[i] = color_desaturate(c, t);
    }
}

/*------------------------------------------------------------------------------
 * GRADIENT IMPLEMENTATION
 *----------------------------------------------------------------------------*/

ColorGradient* gradient_create(int initial_capacity) {
    ColorGradient *g = (ColorGradient *)malloc(sizeof(ColorGradient));
    if (!g) return NULL;

    g->colors = (ColorRGBA *)malloc(initial_capacity * sizeof(ColorRGBA));
    g->positions = (float *)malloc(initial_capacity * sizeof(float));

    if (!g->colors || !g->positions) {
        free(g->colors);
        free(g->positions);
        free(g);
        return NULL;
    }

    g->count = 0;
    g->capacity = initial_capacity;
    return g;
}

void gradient_destroy(ColorGradient *gradient) {
    if (gradient) {
        free(gradient->colors);
        free(gradient->positions);
        free(gradient);
    }
}

void gradient_add_stop(ColorGradient *gradient, float position, ColorRGBA color) {
    if (!gradient) return;

    if (gradient->count >= gradient->capacity) {
        int new_capacity = gradient->capacity * 2;
        ColorRGBA *new_colors = (ColorRGBA *)realloc(gradient->colors, new_capacity * sizeof(ColorRGBA));
        float *new_positions = (float *)realloc(gradient->positions, new_capacity * sizeof(float));

        if (!new_colors || !new_positions) return;

        gradient->colors = new_colors;
        gradient->positions = new_positions;
        gradient->capacity = new_capacity;
    }

    // Insert in sorted order
    int i = gradient->count;
    while (i > 0 && gradient->positions[i - 1] > position) {
        gradient->colors[i] = gradient->colors[i - 1];
        gradient->positions[i] = gradient->positions[i - 1];
        i--;
    }

    gradient->colors[i] = color;
    gradient->positions[i] = position;
    gradient->count++;
}

void gradient_clear(ColorGradient *gradient) {
    if (gradient) gradient->count = 0;
}

ColorRGBA gradient_sample(const ColorGradient *gradient, float t) {
    if (!gradient || gradient->count == 0) return COLOR_BLACK;
    if (gradient->count == 1) return gradient->colors[0];

    t = clampf(t, 0.0f, 1.0f);

    // Find surrounding stops
    int i = 0;
    while (i < gradient->count - 1 && gradient->positions[i + 1] < t) {
        i++;
    }

    if (i >= gradient->count - 1) {
        return gradient->colors[gradient->count - 1];
    }

    float range = gradient->positions[i + 1] - gradient->positions[i];
    float local_t = (range > 0.0001f) ? (t - gradient->positions[i]) / range : 0.0f;

    return color_lerp(gradient->colors[i], gradient->colors[i + 1], local_t);
}

ColorRGBA gradient_sample_hsv(const ColorGradient *gradient, float t) {
    if (!gradient || gradient->count == 0) return COLOR_BLACK;
    if (gradient->count == 1) return gradient->colors[0];

    t = clampf(t, 0.0f, 1.0f);

    int i = 0;
    while (i < gradient->count - 1 && gradient->positions[i + 1] < t) {
        i++;
    }

    if (i >= gradient->count - 1) {
        return gradient->colors[gradient->count - 1];
    }

    float range = gradient->positions[i + 1] - gradient->positions[i];
    float local_t = (range > 0.0001f) ? (t - gradient->positions[i]) / range : 0.0f;

    return color_lerp_hsv(gradient->colors[i], gradient->colors[i + 1], local_t);
}

ColorRGBA gradient_rainbow(float t) {
    return color_from_hsv(t * 360.0f, 1.0f, 1.0f);
}

ColorRGBA gradient_heat(float t) {
    t = clampf(t, 0.0f, 1.0f);

    if (t < 0.33f) {
        return color_lerp(COLOR_BLACK, COLOR_RED, t * 3.0f);
    } else if (t < 0.67f) {
        return color_lerp(COLOR_RED, COLOR_YELLOW, (t - 0.33f) * 3.0f);
    } else {
        return color_lerp(COLOR_YELLOW, COLOR_WHITE, (t - 0.67f) * 3.0f);
    }
}

ColorRGBA gradient_cool(float t) {
    t = clampf(t, 0.0f, 1.0f);
    return color_lerp_hsv(color_from_hex("#00008B"), color_from_hex("#87CEEB"), t);
}

ColorRGBA gradient_grayscale(float t) {
    uint8_t v = (uint8_t)(clampf(t, 0.0f, 1.0f) * 255.0f);
    return color_gray(v);
}

#endif // COLOR_UTILS_IMPLEMENTATION

#endif // COLOR_UTILS_H

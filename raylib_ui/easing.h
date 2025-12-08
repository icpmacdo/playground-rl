/*
 * easing.h - Animation Easing Functions
 *
 * A comprehensive collection of easing functions for smooth animations.
 * Includes all standard easing types (linear, quad, cubic, etc.) and
 * utility functions for tweening.
 *
 * USAGE:
 *   #define EASING_IMPLEMENTATION
 *   #include "easing.h"
 *
 * Define EASING_IMPLEMENTATION in exactly ONE source file before including.
 *
 * All easing functions take a normalized time value t in [0, 1] and return
 * an eased value, typically also in [0, 1] but may overshoot for elastic/back.
 *
 * LICENSE: MIT (same as raylib)
 */

#ifndef EASING_H
#define EASING_H

#include <math.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/*==============================================================================
 * CONSTANTS
 *============================================================================*/

#ifndef EASE_PI
    #define EASE_PI 3.14159265358979323846f
#endif

/*==============================================================================
 * EASING TYPE ENUMERATION
 *============================================================================*/

typedef enum EaseType {
    EASE_LINEAR = 0,

    // Quadratic (t^2)
    EASE_IN_QUAD,
    EASE_OUT_QUAD,
    EASE_IN_OUT_QUAD,

    // Cubic (t^3)
    EASE_IN_CUBIC,
    EASE_OUT_CUBIC,
    EASE_IN_OUT_CUBIC,

    // Quartic (t^4)
    EASE_IN_QUART,
    EASE_OUT_QUART,
    EASE_IN_OUT_QUART,

    // Quintic (t^5)
    EASE_IN_QUINT,
    EASE_OUT_QUINT,
    EASE_IN_OUT_QUINT,

    // Sinusoidal
    EASE_IN_SINE,
    EASE_OUT_SINE,
    EASE_IN_OUT_SINE,

    // Exponential (2^t)
    EASE_IN_EXPO,
    EASE_OUT_EXPO,
    EASE_IN_OUT_EXPO,

    // Circular (sqrt)
    EASE_IN_CIRC,
    EASE_OUT_CIRC,
    EASE_IN_OUT_CIRC,

    // Elastic (spring)
    EASE_IN_ELASTIC,
    EASE_OUT_ELASTIC,
    EASE_IN_OUT_ELASTIC,

    // Back (overshoot)
    EASE_IN_BACK,
    EASE_OUT_BACK,
    EASE_IN_OUT_BACK,

    // Bounce
    EASE_IN_BOUNCE,
    EASE_OUT_BOUNCE,
    EASE_IN_OUT_BOUNCE,

    EASE_TYPE_COUNT
} EaseType;

/*==============================================================================
 * INDIVIDUAL EASING FUNCTIONS
 *============================================================================*/

// Linear
float ease_linear(float t);

// Quadratic
float ease_in_quad(float t);
float ease_out_quad(float t);
float ease_in_out_quad(float t);

// Cubic
float ease_in_cubic(float t);
float ease_out_cubic(float t);
float ease_in_out_cubic(float t);

// Quartic
float ease_in_quart(float t);
float ease_out_quart(float t);
float ease_in_out_quart(float t);

// Quintic
float ease_in_quint(float t);
float ease_out_quint(float t);
float ease_in_out_quint(float t);

// Sinusoidal
float ease_in_sine(float t);
float ease_out_sine(float t);
float ease_in_out_sine(float t);

// Exponential
float ease_in_expo(float t);
float ease_out_expo(float t);
float ease_in_out_expo(float t);

// Circular
float ease_in_circ(float t);
float ease_out_circ(float t);
float ease_in_out_circ(float t);

// Elastic (with configurable parameters)
float ease_in_elastic(float t);
float ease_out_elastic(float t);
float ease_in_out_elastic(float t);
float ease_in_elastic_custom(float t, float amplitude, float period);
float ease_out_elastic_custom(float t, float amplitude, float period);
float ease_in_out_elastic_custom(float t, float amplitude, float period);

// Back (overshoot, with configurable overshoot amount)
float ease_in_back(float t);
float ease_out_back(float t);
float ease_in_out_back(float t);
float ease_in_back_custom(float t, float overshoot);
float ease_out_back_custom(float t, float overshoot);
float ease_in_out_back_custom(float t, float overshoot);

// Bounce
float ease_in_bounce(float t);
float ease_out_bounce(float t);
float ease_in_out_bounce(float t);

/*==============================================================================
 * GENERIC EASING FUNCTION
 *============================================================================*/

// Apply any easing type using the enum
float ease(EaseType type, float t);

// Get the name of an easing type
const char* ease_type_name(EaseType type);

/*==============================================================================
 * TWEENING STRUCTURES AND FUNCTIONS
 *============================================================================*/

// Tween state for animating values over time
typedef struct Tween {
    float start_value;
    float end_value;
    float duration;
    float elapsed;
    EaseType ease_type;
    bool is_playing;
    bool is_complete;
    bool loop;
    bool ping_pong;
    bool reverse;
    int loop_count;      // -1 = infinite, 0 = no loops, n = n loops
    int current_loop;
} Tween;

// Create a new tween
Tween tween_create(float start, float end, float duration, EaseType ease_type);

// Update tween and return current value
float tween_update(Tween *tween, float delta_time);

// Get current value without updating
float tween_get_value(const Tween *tween);

// Get normalized progress (0 to 1)
float tween_get_progress(const Tween *tween);

// Control functions
void tween_play(Tween *tween);
void tween_pause(Tween *tween);
void tween_stop(Tween *tween);
void tween_reset(Tween *tween);
void tween_restart(Tween *tween);
void tween_reverse(Tween *tween);
void tween_set_loop(Tween *tween, int loop_count, bool ping_pong);

// Check if tween is active
bool tween_is_playing(const Tween *tween);
bool tween_is_complete(const Tween *tween);

/*==============================================================================
 * TWEEN SEQUENCE (Chain multiple tweens)
 *============================================================================*/

#define TWEEN_SEQUENCE_MAX 16

typedef struct TweenSequence {
    Tween tweens[TWEEN_SEQUENCE_MAX];
    int count;
    int current_index;
    bool is_playing;
    bool loop;
} TweenSequence;

// Create an empty sequence
TweenSequence tween_sequence_create(void);

// Add a tween to the sequence
bool tween_sequence_add(TweenSequence *seq, float start, float end,
                        float duration, EaseType ease_type);

// Update sequence and get current value
float tween_sequence_update(TweenSequence *seq, float delta_time);

// Control functions
void tween_sequence_play(TweenSequence *seq);
void tween_sequence_reset(TweenSequence *seq);
void tween_sequence_set_loop(TweenSequence *seq, bool loop);
bool tween_sequence_is_complete(const TweenSequence *seq);

/*==============================================================================
 * UTILITY FUNCTIONS
 *============================================================================*/

// Clamp t to [0, 1]
float ease_clamp01(float t);

// Interpolate between two values using easing
float ease_lerp(float start, float end, float t, EaseType type);

// Apply easing to a 2D point (requires vec_math.h types if used together)
// void ease_vec2(Vec2 *result, Vec2 start, Vec2 end, float t, EaseType type);

// Create a custom bezier easing curve (cubic bezier like CSS)
float ease_cubic_bezier(float t, float x1, float y1, float x2, float y2);

// Spring physics simulation
float ease_spring(float t, float damping, float frequency);

#ifdef __cplusplus
}
#endif

/*==============================================================================
 * IMPLEMENTATION
 *============================================================================*/

#ifdef EASING_IMPLEMENTATION

#include <string.h>

/*------------------------------------------------------------------------------
 * HELPER FUNCTIONS
 *----------------------------------------------------------------------------*/

float ease_clamp01(float t) {
    return t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
}

/*------------------------------------------------------------------------------
 * LINEAR
 *----------------------------------------------------------------------------*/

float ease_linear(float t) {
    return t;
}

/*------------------------------------------------------------------------------
 * QUADRATIC
 *----------------------------------------------------------------------------*/

float ease_in_quad(float t) {
    return t * t;
}

float ease_out_quad(float t) {
    return t * (2.0f - t);
}

float ease_in_out_quad(float t) {
    if (t < 0.5f) {
        return 2.0f * t * t;
    }
    return -1.0f + (4.0f - 2.0f * t) * t;
}

/*------------------------------------------------------------------------------
 * CUBIC
 *----------------------------------------------------------------------------*/

float ease_in_cubic(float t) {
    return t * t * t;
}

float ease_out_cubic(float t) {
    float f = t - 1.0f;
    return f * f * f + 1.0f;
}

float ease_in_out_cubic(float t) {
    if (t < 0.5f) {
        return 4.0f * t * t * t;
    }
    float f = 2.0f * t - 2.0f;
    return 0.5f * f * f * f + 1.0f;
}

/*------------------------------------------------------------------------------
 * QUARTIC
 *----------------------------------------------------------------------------*/

float ease_in_quart(float t) {
    return t * t * t * t;
}

float ease_out_quart(float t) {
    float f = t - 1.0f;
    return 1.0f - f * f * f * f;
}

float ease_in_out_quart(float t) {
    if (t < 0.5f) {
        return 8.0f * t * t * t * t;
    }
    float f = t - 1.0f;
    return 1.0f - 8.0f * f * f * f * f;
}

/*------------------------------------------------------------------------------
 * QUINTIC
 *----------------------------------------------------------------------------*/

float ease_in_quint(float t) {
    return t * t * t * t * t;
}

float ease_out_quint(float t) {
    float f = t - 1.0f;
    return f * f * f * f * f + 1.0f;
}

float ease_in_out_quint(float t) {
    if (t < 0.5f) {
        return 16.0f * t * t * t * t * t;
    }
    float f = 2.0f * t - 2.0f;
    return 0.5f * f * f * f * f * f + 1.0f;
}

/*------------------------------------------------------------------------------
 * SINUSOIDAL
 *----------------------------------------------------------------------------*/

float ease_in_sine(float t) {
    return 1.0f - cosf(t * EASE_PI * 0.5f);
}

float ease_out_sine(float t) {
    return sinf(t * EASE_PI * 0.5f);
}

float ease_in_out_sine(float t) {
    return 0.5f * (1.0f - cosf(EASE_PI * t));
}

/*------------------------------------------------------------------------------
 * EXPONENTIAL
 *----------------------------------------------------------------------------*/

float ease_in_expo(float t) {
    return t == 0.0f ? 0.0f : powf(2.0f, 10.0f * (t - 1.0f));
}

float ease_out_expo(float t) {
    return t == 1.0f ? 1.0f : 1.0f - powf(2.0f, -10.0f * t);
}

float ease_in_out_expo(float t) {
    if (t == 0.0f) return 0.0f;
    if (t == 1.0f) return 1.0f;
    if (t < 0.5f) {
        return 0.5f * powf(2.0f, 20.0f * t - 10.0f);
    }
    return 1.0f - 0.5f * powf(2.0f, -20.0f * t + 10.0f);
}

/*------------------------------------------------------------------------------
 * CIRCULAR
 *----------------------------------------------------------------------------*/

float ease_in_circ(float t) {
    return 1.0f - sqrtf(1.0f - t * t);
}

float ease_out_circ(float t) {
    float f = t - 1.0f;
    return sqrtf(1.0f - f * f);
}

float ease_in_out_circ(float t) {
    if (t < 0.5f) {
        return 0.5f * (1.0f - sqrtf(1.0f - 4.0f * t * t));
    }
    float f = 2.0f * t - 2.0f;
    return 0.5f * (sqrtf(1.0f - f * f) + 1.0f);
}

/*------------------------------------------------------------------------------
 * ELASTIC
 *----------------------------------------------------------------------------*/

float ease_in_elastic_custom(float t, float amplitude, float period) {
    if (t == 0.0f) return 0.0f;
    if (t == 1.0f) return 1.0f;

    float s;
    if (amplitude < 1.0f) {
        amplitude = 1.0f;
        s = period / 4.0f;
    } else {
        s = period / (2.0f * EASE_PI) * asinf(1.0f / amplitude);
    }

    t -= 1.0f;
    return -(amplitude * powf(2.0f, 10.0f * t) *
             sinf((t - s) * (2.0f * EASE_PI) / period));
}

float ease_out_elastic_custom(float t, float amplitude, float period) {
    if (t == 0.0f) return 0.0f;
    if (t == 1.0f) return 1.0f;

    float s;
    if (amplitude < 1.0f) {
        amplitude = 1.0f;
        s = period / 4.0f;
    } else {
        s = period / (2.0f * EASE_PI) * asinf(1.0f / amplitude);
    }

    return amplitude * powf(2.0f, -10.0f * t) *
           sinf((t - s) * (2.0f * EASE_PI) / period) + 1.0f;
}

float ease_in_out_elastic_custom(float t, float amplitude, float period) {
    if (t == 0.0f) return 0.0f;
    if (t == 1.0f) return 1.0f;

    float s;
    if (amplitude < 1.0f) {
        amplitude = 1.0f;
        s = period / 4.0f;
    } else {
        s = period / (2.0f * EASE_PI) * asinf(1.0f / amplitude);
    }

    t = t * 2.0f - 1.0f;
    if (t < 0.0f) {
        return -0.5f * amplitude * powf(2.0f, 10.0f * t) *
               sinf((t - s) * (2.0f * EASE_PI) / period);
    }
    return amplitude * powf(2.0f, -10.0f * t) *
           sinf((t - s) * (2.0f * EASE_PI) / period) * 0.5f + 1.0f;
}

float ease_in_elastic(float t) {
    return ease_in_elastic_custom(t, 1.0f, 0.3f);
}

float ease_out_elastic(float t) {
    return ease_out_elastic_custom(t, 1.0f, 0.3f);
}

float ease_in_out_elastic(float t) {
    return ease_in_out_elastic_custom(t, 1.0f, 0.45f);
}

/*------------------------------------------------------------------------------
 * BACK (OVERSHOOT)
 *----------------------------------------------------------------------------*/

#define EASE_BACK_DEFAULT_OVERSHOOT 1.70158f

float ease_in_back_custom(float t, float overshoot) {
    return t * t * ((overshoot + 1.0f) * t - overshoot);
}

float ease_out_back_custom(float t, float overshoot) {
    float f = t - 1.0f;
    return f * f * ((overshoot + 1.0f) * f + overshoot) + 1.0f;
}

float ease_in_out_back_custom(float t, float overshoot) {
    float s = overshoot * 1.525f;
    t *= 2.0f;
    if (t < 1.0f) {
        return 0.5f * (t * t * ((s + 1.0f) * t - s));
    }
    t -= 2.0f;
    return 0.5f * (t * t * ((s + 1.0f) * t + s) + 2.0f);
}

float ease_in_back(float t) {
    return ease_in_back_custom(t, EASE_BACK_DEFAULT_OVERSHOOT);
}

float ease_out_back(float t) {
    return ease_out_back_custom(t, EASE_BACK_DEFAULT_OVERSHOOT);
}

float ease_in_out_back(float t) {
    return ease_in_out_back_custom(t, EASE_BACK_DEFAULT_OVERSHOOT);
}

/*------------------------------------------------------------------------------
 * BOUNCE
 *----------------------------------------------------------------------------*/

float ease_out_bounce(float t) {
    if (t < 1.0f / 2.75f) {
        return 7.5625f * t * t;
    } else if (t < 2.0f / 2.75f) {
        t -= 1.5f / 2.75f;
        return 7.5625f * t * t + 0.75f;
    } else if (t < 2.5f / 2.75f) {
        t -= 2.25f / 2.75f;
        return 7.5625f * t * t + 0.9375f;
    } else {
        t -= 2.625f / 2.75f;
        return 7.5625f * t * t + 0.984375f;
    }
}

float ease_in_bounce(float t) {
    return 1.0f - ease_out_bounce(1.0f - t);
}

float ease_in_out_bounce(float t) {
    if (t < 0.5f) {
        return ease_in_bounce(t * 2.0f) * 0.5f;
    }
    return ease_out_bounce(t * 2.0f - 1.0f) * 0.5f + 0.5f;
}

/*------------------------------------------------------------------------------
 * GENERIC EASING FUNCTION
 *----------------------------------------------------------------------------*/

float ease(EaseType type, float t) {
    switch (type) {
        case EASE_LINEAR:         return ease_linear(t);

        case EASE_IN_QUAD:        return ease_in_quad(t);
        case EASE_OUT_QUAD:       return ease_out_quad(t);
        case EASE_IN_OUT_QUAD:    return ease_in_out_quad(t);

        case EASE_IN_CUBIC:       return ease_in_cubic(t);
        case EASE_OUT_CUBIC:      return ease_out_cubic(t);
        case EASE_IN_OUT_CUBIC:   return ease_in_out_cubic(t);

        case EASE_IN_QUART:       return ease_in_quart(t);
        case EASE_OUT_QUART:      return ease_out_quart(t);
        case EASE_IN_OUT_QUART:   return ease_in_out_quart(t);

        case EASE_IN_QUINT:       return ease_in_quint(t);
        case EASE_OUT_QUINT:      return ease_out_quint(t);
        case EASE_IN_OUT_QUINT:   return ease_in_out_quint(t);

        case EASE_IN_SINE:        return ease_in_sine(t);
        case EASE_OUT_SINE:       return ease_out_sine(t);
        case EASE_IN_OUT_SINE:    return ease_in_out_sine(t);

        case EASE_IN_EXPO:        return ease_in_expo(t);
        case EASE_OUT_EXPO:       return ease_out_expo(t);
        case EASE_IN_OUT_EXPO:    return ease_in_out_expo(t);

        case EASE_IN_CIRC:        return ease_in_circ(t);
        case EASE_OUT_CIRC:       return ease_out_circ(t);
        case EASE_IN_OUT_CIRC:    return ease_in_out_circ(t);

        case EASE_IN_ELASTIC:     return ease_in_elastic(t);
        case EASE_OUT_ELASTIC:    return ease_out_elastic(t);
        case EASE_IN_OUT_ELASTIC: return ease_in_out_elastic(t);

        case EASE_IN_BACK:        return ease_in_back(t);
        case EASE_OUT_BACK:       return ease_out_back(t);
        case EASE_IN_OUT_BACK:    return ease_in_out_back(t);

        case EASE_IN_BOUNCE:      return ease_in_bounce(t);
        case EASE_OUT_BOUNCE:     return ease_out_bounce(t);
        case EASE_IN_OUT_BOUNCE:  return ease_in_out_bounce(t);

        default:                  return t;
    }
}

const char* ease_type_name(EaseType type) {
    static const char* names[] = {
        "Linear",
        "In Quad", "Out Quad", "In Out Quad",
        "In Cubic", "Out Cubic", "In Out Cubic",
        "In Quart", "Out Quart", "In Out Quart",
        "In Quint", "Out Quint", "In Out Quint",
        "In Sine", "Out Sine", "In Out Sine",
        "In Expo", "Out Expo", "In Out Expo",
        "In Circ", "Out Circ", "In Out Circ",
        "In Elastic", "Out Elastic", "In Out Elastic",
        "In Back", "Out Back", "In Out Back",
        "In Bounce", "Out Bounce", "In Out Bounce"
    };

    if (type >= 0 && type < EASE_TYPE_COUNT) {
        return names[type];
    }
    return "Unknown";
}

/*------------------------------------------------------------------------------
 * TWEEN IMPLEMENTATION
 *----------------------------------------------------------------------------*/

Tween tween_create(float start, float end, float duration, EaseType ease_type) {
    Tween tween = {
        .start_value = start,
        .end_value = end,
        .duration = duration > 0.0f ? duration : 0.001f,
        .elapsed = 0.0f,
        .ease_type = ease_type,
        .is_playing = false,
        .is_complete = false,
        .loop = false,
        .ping_pong = false,
        .reverse = false,
        .loop_count = 0,
        .current_loop = 0
    };
    return tween;
}

float tween_update(Tween *tween, float delta_time) {
    if (!tween->is_playing || tween->is_complete) {
        return tween_get_value(tween);
    }

    tween->elapsed += delta_time;

    if (tween->elapsed >= tween->duration) {
        if (tween->loop && (tween->loop_count < 0 || tween->current_loop < tween->loop_count)) {
            tween->elapsed = fmodf(tween->elapsed, tween->duration);
            tween->current_loop++;

            if (tween->ping_pong) {
                tween->reverse = !tween->reverse;
            }
        } else {
            tween->elapsed = tween->duration;
            tween->is_playing = false;
            tween->is_complete = true;
        }
    }

    return tween_get_value(tween);
}

float tween_get_value(const Tween *tween) {
    float t = tween->elapsed / tween->duration;
    t = ease_clamp01(t);

    if (tween->reverse) {
        t = 1.0f - t;
    }

    float eased_t = ease(tween->ease_type, t);
    return tween->start_value + (tween->end_value - tween->start_value) * eased_t;
}

float tween_get_progress(const Tween *tween) {
    return ease_clamp01(tween->elapsed / tween->duration);
}

void tween_play(Tween *tween) {
    tween->is_playing = true;
    if (tween->is_complete) {
        tween_reset(tween);
    }
}

void tween_pause(Tween *tween) {
    tween->is_playing = false;
}

void tween_stop(Tween *tween) {
    tween->is_playing = false;
    tween->elapsed = 0.0f;
    tween->is_complete = false;
    tween->reverse = false;
    tween->current_loop = 0;
}

void tween_reset(Tween *tween) {
    tween->elapsed = 0.0f;
    tween->is_complete = false;
    tween->reverse = false;
    tween->current_loop = 0;
}

void tween_restart(Tween *tween) {
    tween_reset(tween);
    tween_play(tween);
}

void tween_reverse(Tween *tween) {
    float temp = tween->start_value;
    tween->start_value = tween->end_value;
    tween->end_value = temp;
    tween->elapsed = tween->duration - tween->elapsed;
}

void tween_set_loop(Tween *tween, int loop_count, bool ping_pong) {
    tween->loop = true;
    tween->loop_count = loop_count;
    tween->ping_pong = ping_pong;
}

bool tween_is_playing(const Tween *tween) {
    return tween->is_playing;
}

bool tween_is_complete(const Tween *tween) {
    return tween->is_complete;
}

/*------------------------------------------------------------------------------
 * TWEEN SEQUENCE IMPLEMENTATION
 *----------------------------------------------------------------------------*/

TweenSequence tween_sequence_create(void) {
    TweenSequence seq = {
        .count = 0,
        .current_index = 0,
        .is_playing = false,
        .loop = false
    };
    return seq;
}

bool tween_sequence_add(TweenSequence *seq, float start, float end,
                        float duration, EaseType ease_type) {
    if (seq->count >= TWEEN_SEQUENCE_MAX) {
        return false;
    }

    seq->tweens[seq->count] = tween_create(start, end, duration, ease_type);
    seq->count++;
    return true;
}

float tween_sequence_update(TweenSequence *seq, float delta_time) {
    if (!seq->is_playing || seq->count == 0) {
        if (seq->count > 0) {
            return tween_get_value(&seq->tweens[seq->current_index]);
        }
        return 0.0f;
    }

    Tween *current = &seq->tweens[seq->current_index];

    if (!current->is_playing && !current->is_complete) {
        tween_play(current);
    }

    float value = tween_update(current, delta_time);

    if (current->is_complete) {
        seq->current_index++;

        if (seq->current_index >= seq->count) {
            if (seq->loop) {
                tween_sequence_reset(seq);
                seq->is_playing = true;
            } else {
                seq->is_playing = false;
                seq->current_index = seq->count - 1;
            }
        } else {
            tween_play(&seq->tweens[seq->current_index]);
        }
    }

    return value;
}

void tween_sequence_play(TweenSequence *seq) {
    seq->is_playing = true;
    if (seq->count > 0 && !seq->tweens[seq->current_index].is_playing) {
        tween_play(&seq->tweens[seq->current_index]);
    }
}

void tween_sequence_reset(TweenSequence *seq) {
    seq->current_index = 0;
    for (int i = 0; i < seq->count; i++) {
        tween_reset(&seq->tweens[i]);
    }
}

void tween_sequence_set_loop(TweenSequence *seq, bool loop) {
    seq->loop = loop;
}

bool tween_sequence_is_complete(const TweenSequence *seq) {
    return !seq->is_playing && seq->current_index >= seq->count - 1 &&
           (seq->count == 0 || seq->tweens[seq->count - 1].is_complete);
}

/*------------------------------------------------------------------------------
 * UTILITY FUNCTIONS IMPLEMENTATION
 *----------------------------------------------------------------------------*/

float ease_lerp(float start, float end, float t, EaseType type) {
    float eased_t = ease(type, ease_clamp01(t));
    return start + (end - start) * eased_t;
}

// Attempt to find t for a given x using Newton's method
static float cubic_bezier_sample(float t, float a1, float a2) {
    // B(t) = 3(1-t)^2*t*P1 + 3(1-t)*t^2*P2 + t^3
    // For a cubic bezier with P0=(0,0), P1=(x1,y1), P2=(x2,y2), P3=(1,1)
    float t2 = t * t;
    float t3 = t2 * t;
    float mt = 1.0f - t;
    float mt2 = mt * mt;

    return 3.0f * mt2 * t * a1 + 3.0f * mt * t2 * a2 + t3;
}

static float cubic_bezier_slope(float t, float a1, float a2) {
    float t2 = t * t;
    float mt = 1.0f - t;
    float mt2 = mt * mt;

    return 3.0f * mt2 * a1 + 6.0f * mt * t * (a2 - a1) + 3.0f * t2 * (1.0f - a2);
}

static float cubic_bezier_get_t_for_x(float x, float x1, float x2) {
    // Newton-Raphson iteration
    float t = x;

    for (int i = 0; i < 8; i++) {
        float current_x = cubic_bezier_sample(t, x1, x2);
        float error = current_x - x;
        if (fabsf(error) < 1e-6f) break;

        float slope = cubic_bezier_slope(t, x1, x2);
        if (fabsf(slope) < 1e-6f) break;

        t -= error / slope;
    }

    return t;
}

float ease_cubic_bezier(float t, float x1, float y1, float x2, float y2) {
    if (t <= 0.0f) return 0.0f;
    if (t >= 1.0f) return 1.0f;

    // Get the t value for our x position
    float bezier_t = cubic_bezier_get_t_for_x(t, x1, x2);

    // Calculate y for that t
    return cubic_bezier_sample(bezier_t, y1, y2);
}

float ease_spring(float t, float damping, float frequency) {
    if (t <= 0.0f) return 0.0f;
    if (t >= 1.0f) return 1.0f;

    float omega = 2.0f * EASE_PI * frequency;
    float decay = expf(-damping * t);
    return 1.0f - decay * cosf(omega * t);
}

#endif // EASING_IMPLEMENTATION

#endif // EASING_H

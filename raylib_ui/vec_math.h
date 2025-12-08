/*
 * vec_math.h - Vector and Matrix Math Utilities
 *
 * A lightweight, header-only math library for 2D/3D graphics and physics.
 * Provides vectors (2D, 3D, 4D), matrices (2x2, 3x3, 4x4), and common operations.
 *
 * USAGE:
 *   #define VEC_MATH_IMPLEMENTATION
 *   #include "vec_math.h"
 *
 * Define VEC_MATH_IMPLEMENTATION in exactly ONE source file before including.
 *
 * LICENSE: MIT (same as raylib)
 */

#ifndef VEC_MATH_H
#define VEC_MATH_H

#include <math.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/*==============================================================================
 * CONSTANTS
 *============================================================================*/

#ifndef VM_PI
    #define VM_PI 3.14159265358979323846f
#endif

#ifndef VM_DEG2RAD
    #define VM_DEG2RAD (VM_PI / 180.0f)
#endif

#ifndef VM_RAD2DEG
    #define VM_RAD2DEG (180.0f / VM_PI)
#endif

#ifndef VM_EPSILON
    #define VM_EPSILON 1e-6f
#endif

/*==============================================================================
 * TYPE DEFINITIONS
 *============================================================================*/

// 2D Vector
typedef struct Vec2 {
    float x;
    float y;
} Vec2;

// 3D Vector
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

// 4D Vector (useful for colors, quaternions, homogeneous coords)
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

// 2x2 Matrix (column-major)
typedef struct Mat2 {
    float m[4];  // [m0, m1, m2, m3] = column-major
} Mat2;

// 3x3 Matrix (column-major)
typedef struct Mat3 {
    float m[9];
} Mat3;

// 4x4 Matrix (column-major, compatible with OpenGL)
typedef struct Mat4 {
    float m[16];
} Mat4;

// Rectangle (for 2D operations)
typedef struct Rect {
    float x;
    float y;
    float width;
    float height;
} Rect;

/*==============================================================================
 * VEC2 FUNCTIONS
 *============================================================================*/

// Constructors
Vec2 vec2_new(float x, float y);
Vec2 vec2_zero(void);
Vec2 vec2_one(void);
Vec2 vec2_up(void);
Vec2 vec2_down(void);
Vec2 vec2_left(void);
Vec2 vec2_right(void);

// Basic operations
Vec2 vec2_add(Vec2 a, Vec2 b);
Vec2 vec2_sub(Vec2 a, Vec2 b);
Vec2 vec2_mul(Vec2 a, Vec2 b);
Vec2 vec2_div(Vec2 a, Vec2 b);
Vec2 vec2_scale(Vec2 v, float s);
Vec2 vec2_negate(Vec2 v);

// Vector math
float vec2_dot(Vec2 a, Vec2 b);
float vec2_cross(Vec2 a, Vec2 b);  // Returns scalar (z-component of 3D cross)
float vec2_length(Vec2 v);
float vec2_length_sq(Vec2 v);
float vec2_distance(Vec2 a, Vec2 b);
float vec2_distance_sq(Vec2 a, Vec2 b);
Vec2 vec2_normalize(Vec2 v);
Vec2 vec2_normalize_safe(Vec2 v);  // Returns zero if length is near zero

// Transformations
Vec2 vec2_rotate(Vec2 v, float angle_rad);
Vec2 vec2_rotate_around(Vec2 v, Vec2 pivot, float angle_rad);
Vec2 vec2_reflect(Vec2 v, Vec2 normal);
Vec2 vec2_project(Vec2 v, Vec2 onto);
Vec2 vec2_perpendicular(Vec2 v);  // 90 degree rotation

// Interpolation
Vec2 vec2_lerp(Vec2 a, Vec2 b, float t);
Vec2 vec2_slerp(Vec2 a, Vec2 b, float t);  // Spherical interpolation
Vec2 vec2_move_towards(Vec2 current, Vec2 target, float max_distance);
Vec2 vec2_smooth_damp(Vec2 current, Vec2 target, Vec2 *velocity, float smooth_time, float delta_time);

// Utility
float vec2_angle(Vec2 v);  // Angle from positive x-axis
float vec2_angle_between(Vec2 a, Vec2 b);
Vec2 vec2_clamp(Vec2 v, Vec2 min, Vec2 max);
Vec2 vec2_clamp_length(Vec2 v, float max_length);
Vec2 vec2_min(Vec2 a, Vec2 b);
Vec2 vec2_max(Vec2 a, Vec2 b);
Vec2 vec2_abs(Vec2 v);
Vec2 vec2_floor(Vec2 v);
Vec2 vec2_ceil(Vec2 v);
Vec2 vec2_round(Vec2 v);
Vec2 vec2_fract(Vec2 v);
bool vec2_equals(Vec2 a, Vec2 b);
bool vec2_nearly_equals(Vec2 a, Vec2 b, float epsilon);

/*==============================================================================
 * VEC3 FUNCTIONS
 *============================================================================*/

// Constructors
Vec3 vec3_new(float x, float y, float z);
Vec3 vec3_zero(void);
Vec3 vec3_one(void);
Vec3 vec3_up(void);
Vec3 vec3_down(void);
Vec3 vec3_left(void);
Vec3 vec3_right(void);
Vec3 vec3_forward(void);
Vec3 vec3_back(void);
Vec3 vec3_from_vec2(Vec2 v, float z);

// Basic operations
Vec3 vec3_add(Vec3 a, Vec3 b);
Vec3 vec3_sub(Vec3 a, Vec3 b);
Vec3 vec3_mul(Vec3 a, Vec3 b);
Vec3 vec3_div(Vec3 a, Vec3 b);
Vec3 vec3_scale(Vec3 v, float s);
Vec3 vec3_negate(Vec3 v);

// Vector math
float vec3_dot(Vec3 a, Vec3 b);
Vec3 vec3_cross(Vec3 a, Vec3 b);
float vec3_length(Vec3 v);
float vec3_length_sq(Vec3 v);
float vec3_distance(Vec3 a, Vec3 b);
float vec3_distance_sq(Vec3 a, Vec3 b);
Vec3 vec3_normalize(Vec3 v);
Vec3 vec3_normalize_safe(Vec3 v);

// Transformations
Vec3 vec3_reflect(Vec3 v, Vec3 normal);
Vec3 vec3_project(Vec3 v, Vec3 onto);
Vec3 vec3_project_on_plane(Vec3 v, Vec3 plane_normal);

// Interpolation
Vec3 vec3_lerp(Vec3 a, Vec3 b, float t);
Vec3 vec3_slerp(Vec3 a, Vec3 b, float t);
Vec3 vec3_move_towards(Vec3 current, Vec3 target, float max_distance);

// Utility
Vec3 vec3_clamp(Vec3 v, Vec3 min, Vec3 max);
Vec3 vec3_clamp_length(Vec3 v, float max_length);
Vec3 vec3_min(Vec3 a, Vec3 b);
Vec3 vec3_max(Vec3 a, Vec3 b);
Vec3 vec3_abs(Vec3 v);
Vec3 vec3_floor(Vec3 v);
Vec3 vec3_ceil(Vec3 v);
Vec3 vec3_round(Vec3 v);
bool vec3_equals(Vec3 a, Vec3 b);
bool vec3_nearly_equals(Vec3 a, Vec3 b, float epsilon);

/*==============================================================================
 * VEC4 FUNCTIONS
 *============================================================================*/

Vec4 vec4_new(float x, float y, float z, float w);
Vec4 vec4_zero(void);
Vec4 vec4_one(void);
Vec4 vec4_from_vec3(Vec3 v, float w);

Vec4 vec4_add(Vec4 a, Vec4 b);
Vec4 vec4_sub(Vec4 a, Vec4 b);
Vec4 vec4_scale(Vec4 v, float s);
float vec4_dot(Vec4 a, Vec4 b);
float vec4_length(Vec4 v);
Vec4 vec4_normalize(Vec4 v);
Vec4 vec4_lerp(Vec4 a, Vec4 b, float t);

/*==============================================================================
 * MATRIX FUNCTIONS
 *============================================================================*/

// Mat2 operations
Mat2 mat2_identity(void);
Mat2 mat2_rotation(float angle_rad);
Mat2 mat2_scale(float sx, float sy);
Mat2 mat2_mul(Mat2 a, Mat2 b);
Vec2 mat2_transform(Mat2 m, Vec2 v);
float mat2_determinant(Mat2 m);
Mat2 mat2_inverse(Mat2 m);
Mat2 mat2_transpose(Mat2 m);

// Mat3 operations
Mat3 mat3_identity(void);
Mat3 mat3_translation(float tx, float ty);
Mat3 mat3_rotation(float angle_rad);
Mat3 mat3_scale(float sx, float sy);
Mat3 mat3_mul(Mat3 a, Mat3 b);
Vec2 mat3_transform_point(Mat3 m, Vec2 v);
Vec2 mat3_transform_vector(Mat3 m, Vec2 v);
float mat3_determinant(Mat3 m);
Mat3 mat3_inverse(Mat3 m);
Mat3 mat3_transpose(Mat3 m);

// Mat4 operations (4x4 for 3D transformations)
Mat4 mat4_identity(void);
Mat4 mat4_translation(float tx, float ty, float tz);
Mat4 mat4_rotation_x(float angle_rad);
Mat4 mat4_rotation_y(float angle_rad);
Mat4 mat4_rotation_z(float angle_rad);
Mat4 mat4_rotation_axis(Vec3 axis, float angle_rad);
Mat4 mat4_scale(float sx, float sy, float sz);
Mat4 mat4_mul(Mat4 a, Mat4 b);
Vec3 mat4_transform_point(Mat4 m, Vec3 v);
Vec3 mat4_transform_vector(Mat4 m, Vec3 v);
Vec4 mat4_transform(Mat4 m, Vec4 v);
float mat4_determinant(Mat4 m);
Mat4 mat4_inverse(Mat4 m);
Mat4 mat4_transpose(Mat4 m);

// Projection matrices
Mat4 mat4_ortho(float left, float right, float bottom, float top, float near, float far);
Mat4 mat4_perspective(float fov_rad, float aspect, float near, float far);
Mat4 mat4_look_at(Vec3 eye, Vec3 target, Vec3 up);

/*==============================================================================
 * RECT FUNCTIONS
 *============================================================================*/

Rect rect_new(float x, float y, float width, float height);
Rect rect_from_center(float cx, float cy, float width, float height);
Rect rect_from_points(Vec2 p1, Vec2 p2);

bool rect_contains_point(Rect r, Vec2 p);
bool rect_overlaps(Rect a, Rect b);
Rect rect_intersection(Rect a, Rect b);
Rect rect_union(Rect a, Rect b);
Rect rect_expand(Rect r, float amount);
Rect rect_translate(Rect r, Vec2 offset);

Vec2 rect_center(Rect r);
Vec2 rect_min(Rect r);
Vec2 rect_max(Rect r);
Vec2 rect_size(Rect r);
float rect_area(Rect r);
float rect_perimeter(Rect r);

/*==============================================================================
 * UTILITY FUNCTIONS
 *============================================================================*/

float vm_clampf(float value, float min, float max);
float vm_lerpf(float a, float b, float t);
float vm_inverse_lerp(float a, float b, float value);
float vm_remap(float value, float from_min, float from_max, float to_min, float to_max);
float vm_smoothstep(float edge0, float edge1, float x);
float vm_smootherstep(float edge0, float edge1, float x);
int vm_sign(float x);
float vm_wrap(float value, float min, float max);
float vm_ping_pong(float t, float length);

#ifdef __cplusplus
}
#endif

/*==============================================================================
 * IMPLEMENTATION
 *============================================================================*/

#ifdef VEC_MATH_IMPLEMENTATION

#include <stdlib.h>

/*------------------------------------------------------------------------------
 * VEC2 IMPLEMENTATION
 *----------------------------------------------------------------------------*/

Vec2 vec2_new(float x, float y) {
    return (Vec2){ x, y };
}

Vec2 vec2_zero(void) {
    return (Vec2){ 0.0f, 0.0f };
}

Vec2 vec2_one(void) {
    return (Vec2){ 1.0f, 1.0f };
}

Vec2 vec2_up(void) {
    return (Vec2){ 0.0f, -1.0f };
}

Vec2 vec2_down(void) {
    return (Vec2){ 0.0f, 1.0f };
}

Vec2 vec2_left(void) {
    return (Vec2){ -1.0f, 0.0f };
}

Vec2 vec2_right(void) {
    return (Vec2){ 1.0f, 0.0f };
}

Vec2 vec2_add(Vec2 a, Vec2 b) {
    return (Vec2){ a.x + b.x, a.y + b.y };
}

Vec2 vec2_sub(Vec2 a, Vec2 b) {
    return (Vec2){ a.x - b.x, a.y - b.y };
}

Vec2 vec2_mul(Vec2 a, Vec2 b) {
    return (Vec2){ a.x * b.x, a.y * b.y };
}

Vec2 vec2_div(Vec2 a, Vec2 b) {
    return (Vec2){ a.x / b.x, a.y / b.y };
}

Vec2 vec2_scale(Vec2 v, float s) {
    return (Vec2){ v.x * s, v.y * s };
}

Vec2 vec2_negate(Vec2 v) {
    return (Vec2){ -v.x, -v.y };
}

float vec2_dot(Vec2 a, Vec2 b) {
    return a.x * b.x + a.y * b.y;
}

float vec2_cross(Vec2 a, Vec2 b) {
    return a.x * b.y - a.y * b.x;
}

float vec2_length(Vec2 v) {
    return sqrtf(v.x * v.x + v.y * v.y);
}

float vec2_length_sq(Vec2 v) {
    return v.x * v.x + v.y * v.y;
}

float vec2_distance(Vec2 a, Vec2 b) {
    return vec2_length(vec2_sub(b, a));
}

float vec2_distance_sq(Vec2 a, Vec2 b) {
    return vec2_length_sq(vec2_sub(b, a));
}

Vec2 vec2_normalize(Vec2 v) {
    float len = vec2_length(v);
    return (Vec2){ v.x / len, v.y / len };
}

Vec2 vec2_normalize_safe(Vec2 v) {
    float len = vec2_length(v);
    if (len < VM_EPSILON) return vec2_zero();
    return (Vec2){ v.x / len, v.y / len };
}

Vec2 vec2_rotate(Vec2 v, float angle_rad) {
    float c = cosf(angle_rad);
    float s = sinf(angle_rad);
    return (Vec2){
        v.x * c - v.y * s,
        v.x * s + v.y * c
    };
}

Vec2 vec2_rotate_around(Vec2 v, Vec2 pivot, float angle_rad) {
    Vec2 translated = vec2_sub(v, pivot);
    Vec2 rotated = vec2_rotate(translated, angle_rad);
    return vec2_add(rotated, pivot);
}

Vec2 vec2_reflect(Vec2 v, Vec2 normal) {
    float d = 2.0f * vec2_dot(v, normal);
    return (Vec2){
        v.x - d * normal.x,
        v.y - d * normal.y
    };
}

Vec2 vec2_project(Vec2 v, Vec2 onto) {
    float d = vec2_dot(onto, onto);
    if (d < VM_EPSILON) return vec2_zero();
    float s = vec2_dot(v, onto) / d;
    return vec2_scale(onto, s);
}

Vec2 vec2_perpendicular(Vec2 v) {
    return (Vec2){ -v.y, v.x };
}

Vec2 vec2_lerp(Vec2 a, Vec2 b, float t) {
    return (Vec2){
        a.x + (b.x - a.x) * t,
        a.y + (b.y - a.y) * t
    };
}

Vec2 vec2_slerp(Vec2 a, Vec2 b, float t) {
    float dot = vm_clampf(vec2_dot(a, b), -1.0f, 1.0f);
    float theta = acosf(dot) * t;
    Vec2 relative = vec2_normalize_safe(vec2_sub(b, vec2_scale(a, dot)));
    return vec2_add(vec2_scale(a, cosf(theta)), vec2_scale(relative, sinf(theta)));
}

Vec2 vec2_move_towards(Vec2 current, Vec2 target, float max_distance) {
    Vec2 diff = vec2_sub(target, current);
    float dist = vec2_length(diff);
    if (dist <= max_distance || dist < VM_EPSILON) {
        return target;
    }
    return vec2_add(current, vec2_scale(diff, max_distance / dist));
}

Vec2 vec2_smooth_damp(Vec2 current, Vec2 target, Vec2 *velocity, float smooth_time, float delta_time) {
    smooth_time = fmaxf(0.0001f, smooth_time);
    float omega = 2.0f / smooth_time;
    float x = omega * delta_time;
    float exp_factor = 1.0f / (1.0f + x + 0.48f * x * x + 0.235f * x * x * x);

    Vec2 change = vec2_sub(current, target);
    Vec2 temp = vec2_add(vec2_scale(*velocity, omega), change);
    temp = vec2_scale(temp, delta_time);
    *velocity = vec2_scale(vec2_sub(*velocity, vec2_scale(temp, omega)), exp_factor);

    Vec2 result = vec2_add(target, vec2_scale(vec2_add(change, temp), exp_factor));

    // Prevent overshooting
    if (vec2_dot(vec2_sub(target, current), vec2_sub(result, target)) > 0) {
        result = target;
        *velocity = vec2_zero();
    }

    return result;
}

float vec2_angle(Vec2 v) {
    return atan2f(v.y, v.x);
}

float vec2_angle_between(Vec2 a, Vec2 b) {
    float dot = vec2_dot(a, b);
    float len = vec2_length(a) * vec2_length(b);
    if (len < VM_EPSILON) return 0.0f;
    return acosf(vm_clampf(dot / len, -1.0f, 1.0f));
}

Vec2 vec2_clamp(Vec2 v, Vec2 min, Vec2 max) {
    return (Vec2){
        vm_clampf(v.x, min.x, max.x),
        vm_clampf(v.y, min.y, max.y)
    };
}

Vec2 vec2_clamp_length(Vec2 v, float max_length) {
    float len_sq = vec2_length_sq(v);
    if (len_sq > max_length * max_length) {
        float len = sqrtf(len_sq);
        return vec2_scale(v, max_length / len);
    }
    return v;
}

Vec2 vec2_min(Vec2 a, Vec2 b) {
    return (Vec2){
        fminf(a.x, b.x),
        fminf(a.y, b.y)
    };
}

Vec2 vec2_max(Vec2 a, Vec2 b) {
    return (Vec2){
        fmaxf(a.x, b.x),
        fmaxf(a.y, b.y)
    };
}

Vec2 vec2_abs(Vec2 v) {
    return (Vec2){ fabsf(v.x), fabsf(v.y) };
}

Vec2 vec2_floor(Vec2 v) {
    return (Vec2){ floorf(v.x), floorf(v.y) };
}

Vec2 vec2_ceil(Vec2 v) {
    return (Vec2){ ceilf(v.x), ceilf(v.y) };
}

Vec2 vec2_round(Vec2 v) {
    return (Vec2){ roundf(v.x), roundf(v.y) };
}

Vec2 vec2_fract(Vec2 v) {
    return (Vec2){ v.x - floorf(v.x), v.y - floorf(v.y) };
}

bool vec2_equals(Vec2 a, Vec2 b) {
    return a.x == b.x && a.y == b.y;
}

bool vec2_nearly_equals(Vec2 a, Vec2 b, float epsilon) {
    return fabsf(a.x - b.x) < epsilon && fabsf(a.y - b.y) < epsilon;
}

/*------------------------------------------------------------------------------
 * VEC3 IMPLEMENTATION
 *----------------------------------------------------------------------------*/

Vec3 vec3_new(float x, float y, float z) {
    return (Vec3){ x, y, z };
}

Vec3 vec3_zero(void) {
    return (Vec3){ 0.0f, 0.0f, 0.0f };
}

Vec3 vec3_one(void) {
    return (Vec3){ 1.0f, 1.0f, 1.0f };
}

Vec3 vec3_up(void) {
    return (Vec3){ 0.0f, 1.0f, 0.0f };
}

Vec3 vec3_down(void) {
    return (Vec3){ 0.0f, -1.0f, 0.0f };
}

Vec3 vec3_left(void) {
    return (Vec3){ -1.0f, 0.0f, 0.0f };
}

Vec3 vec3_right(void) {
    return (Vec3){ 1.0f, 0.0f, 0.0f };
}

Vec3 vec3_forward(void) {
    return (Vec3){ 0.0f, 0.0f, -1.0f };
}

Vec3 vec3_back(void) {
    return (Vec3){ 0.0f, 0.0f, 1.0f };
}

Vec3 vec3_from_vec2(Vec2 v, float z) {
    return (Vec3){ v.x, v.y, z };
}

Vec3 vec3_add(Vec3 a, Vec3 b) {
    return (Vec3){ a.x + b.x, a.y + b.y, a.z + b.z };
}

Vec3 vec3_sub(Vec3 a, Vec3 b) {
    return (Vec3){ a.x - b.x, a.y - b.y, a.z - b.z };
}

Vec3 vec3_mul(Vec3 a, Vec3 b) {
    return (Vec3){ a.x * b.x, a.y * b.y, a.z * b.z };
}

Vec3 vec3_div(Vec3 a, Vec3 b) {
    return (Vec3){ a.x / b.x, a.y / b.y, a.z / b.z };
}

Vec3 vec3_scale(Vec3 v, float s) {
    return (Vec3){ v.x * s, v.y * s, v.z * s };
}

Vec3 vec3_negate(Vec3 v) {
    return (Vec3){ -v.x, -v.y, -v.z };
}

float vec3_dot(Vec3 a, Vec3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vec3 vec3_cross(Vec3 a, Vec3 b) {
    return (Vec3){
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

float vec3_length(Vec3 v) {
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

float vec3_length_sq(Vec3 v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

float vec3_distance(Vec3 a, Vec3 b) {
    return vec3_length(vec3_sub(b, a));
}

float vec3_distance_sq(Vec3 a, Vec3 b) {
    return vec3_length_sq(vec3_sub(b, a));
}

Vec3 vec3_normalize(Vec3 v) {
    float len = vec3_length(v);
    return (Vec3){ v.x / len, v.y / len, v.z / len };
}

Vec3 vec3_normalize_safe(Vec3 v) {
    float len = vec3_length(v);
    if (len < VM_EPSILON) return vec3_zero();
    return (Vec3){ v.x / len, v.y / len, v.z / len };
}

Vec3 vec3_reflect(Vec3 v, Vec3 normal) {
    float d = 2.0f * vec3_dot(v, normal);
    return (Vec3){
        v.x - d * normal.x,
        v.y - d * normal.y,
        v.z - d * normal.z
    };
}

Vec3 vec3_project(Vec3 v, Vec3 onto) {
    float d = vec3_dot(onto, onto);
    if (d < VM_EPSILON) return vec3_zero();
    float s = vec3_dot(v, onto) / d;
    return vec3_scale(onto, s);
}

Vec3 vec3_project_on_plane(Vec3 v, Vec3 plane_normal) {
    return vec3_sub(v, vec3_project(v, plane_normal));
}

Vec3 vec3_lerp(Vec3 a, Vec3 b, float t) {
    return (Vec3){
        a.x + (b.x - a.x) * t,
        a.y + (b.y - a.y) * t,
        a.z + (b.z - a.z) * t
    };
}

Vec3 vec3_slerp(Vec3 a, Vec3 b, float t) {
    float dot = vm_clampf(vec3_dot(a, b), -1.0f, 1.0f);
    float theta = acosf(dot) * t;
    Vec3 relative = vec3_normalize_safe(vec3_sub(b, vec3_scale(a, dot)));
    return vec3_add(vec3_scale(a, cosf(theta)), vec3_scale(relative, sinf(theta)));
}

Vec3 vec3_move_towards(Vec3 current, Vec3 target, float max_distance) {
    Vec3 diff = vec3_sub(target, current);
    float dist = vec3_length(diff);
    if (dist <= max_distance || dist < VM_EPSILON) {
        return target;
    }
    return vec3_add(current, vec3_scale(diff, max_distance / dist));
}

Vec3 vec3_clamp(Vec3 v, Vec3 min, Vec3 max) {
    return (Vec3){
        vm_clampf(v.x, min.x, max.x),
        vm_clampf(v.y, min.y, max.y),
        vm_clampf(v.z, min.z, max.z)
    };
}

Vec3 vec3_clamp_length(Vec3 v, float max_length) {
    float len_sq = vec3_length_sq(v);
    if (len_sq > max_length * max_length) {
        float len = sqrtf(len_sq);
        return vec3_scale(v, max_length / len);
    }
    return v;
}

Vec3 vec3_min(Vec3 a, Vec3 b) {
    return (Vec3){
        fminf(a.x, b.x),
        fminf(a.y, b.y),
        fminf(a.z, b.z)
    };
}

Vec3 vec3_max(Vec3 a, Vec3 b) {
    return (Vec3){
        fmaxf(a.x, b.x),
        fmaxf(a.y, b.y),
        fmaxf(a.z, b.z)
    };
}

Vec3 vec3_abs(Vec3 v) {
    return (Vec3){ fabsf(v.x), fabsf(v.y), fabsf(v.z) };
}

Vec3 vec3_floor(Vec3 v) {
    return (Vec3){ floorf(v.x), floorf(v.y), floorf(v.z) };
}

Vec3 vec3_ceil(Vec3 v) {
    return (Vec3){ ceilf(v.x), ceilf(v.y), ceilf(v.z) };
}

Vec3 vec3_round(Vec3 v) {
    return (Vec3){ roundf(v.x), roundf(v.y), roundf(v.z) };
}

bool vec3_equals(Vec3 a, Vec3 b) {
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

bool vec3_nearly_equals(Vec3 a, Vec3 b, float epsilon) {
    return fabsf(a.x - b.x) < epsilon &&
           fabsf(a.y - b.y) < epsilon &&
           fabsf(a.z - b.z) < epsilon;
}

/*------------------------------------------------------------------------------
 * VEC4 IMPLEMENTATION
 *----------------------------------------------------------------------------*/

Vec4 vec4_new(float x, float y, float z, float w) {
    return (Vec4){ x, y, z, w };
}

Vec4 vec4_zero(void) {
    return (Vec4){ 0.0f, 0.0f, 0.0f, 0.0f };
}

Vec4 vec4_one(void) {
    return (Vec4){ 1.0f, 1.0f, 1.0f, 1.0f };
}

Vec4 vec4_from_vec3(Vec3 v, float w) {
    return (Vec4){ v.x, v.y, v.z, w };
}

Vec4 vec4_add(Vec4 a, Vec4 b) {
    return (Vec4){ a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w };
}

Vec4 vec4_sub(Vec4 a, Vec4 b) {
    return (Vec4){ a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w };
}

Vec4 vec4_scale(Vec4 v, float s) {
    return (Vec4){ v.x * s, v.y * s, v.z * s, v.w * s };
}

float vec4_dot(Vec4 a, Vec4 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

float vec4_length(Vec4 v) {
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z + v.w * v.w);
}

Vec4 vec4_normalize(Vec4 v) {
    float len = vec4_length(v);
    if (len < VM_EPSILON) return vec4_zero();
    return (Vec4){ v.x / len, v.y / len, v.z / len, v.w / len };
}

Vec4 vec4_lerp(Vec4 a, Vec4 b, float t) {
    return (Vec4){
        a.x + (b.x - a.x) * t,
        a.y + (b.y - a.y) * t,
        a.z + (b.z - a.z) * t,
        a.w + (b.w - a.w) * t
    };
}

/*------------------------------------------------------------------------------
 * MAT2 IMPLEMENTATION
 *----------------------------------------------------------------------------*/

Mat2 mat2_identity(void) {
    return (Mat2){{ 1.0f, 0.0f, 0.0f, 1.0f }};
}

Mat2 mat2_rotation(float angle_rad) {
    float c = cosf(angle_rad);
    float s = sinf(angle_rad);
    return (Mat2){{ c, s, -s, c }};
}

Mat2 mat2_scale(float sx, float sy) {
    return (Mat2){{ sx, 0.0f, 0.0f, sy }};
}

Mat2 mat2_mul(Mat2 a, Mat2 b) {
    return (Mat2){{
        a.m[0] * b.m[0] + a.m[2] * b.m[1],
        a.m[1] * b.m[0] + a.m[3] * b.m[1],
        a.m[0] * b.m[2] + a.m[2] * b.m[3],
        a.m[1] * b.m[2] + a.m[3] * b.m[3]
    }};
}

Vec2 mat2_transform(Mat2 m, Vec2 v) {
    return (Vec2){
        m.m[0] * v.x + m.m[2] * v.y,
        m.m[1] * v.x + m.m[3] * v.y
    };
}

float mat2_determinant(Mat2 m) {
    return m.m[0] * m.m[3] - m.m[2] * m.m[1];
}

Mat2 mat2_inverse(Mat2 m) {
    float det = mat2_determinant(m);
    if (fabsf(det) < VM_EPSILON) return mat2_identity();
    float inv_det = 1.0f / det;
    return (Mat2){{
        m.m[3] * inv_det,
        -m.m[1] * inv_det,
        -m.m[2] * inv_det,
        m.m[0] * inv_det
    }};
}

Mat2 mat2_transpose(Mat2 m) {
    return (Mat2){{ m.m[0], m.m[2], m.m[1], m.m[3] }};
}

/*------------------------------------------------------------------------------
 * MAT3 IMPLEMENTATION
 *----------------------------------------------------------------------------*/

Mat3 mat3_identity(void) {
    return (Mat3){{
        1.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 1.0f
    }};
}

Mat3 mat3_translation(float tx, float ty) {
    return (Mat3){{
        1.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f,
        tx, ty, 1.0f
    }};
}

Mat3 mat3_rotation(float angle_rad) {
    float c = cosf(angle_rad);
    float s = sinf(angle_rad);
    return (Mat3){{
        c, s, 0.0f,
        -s, c, 0.0f,
        0.0f, 0.0f, 1.0f
    }};
}

Mat3 mat3_scale(float sx, float sy) {
    return (Mat3){{
        sx, 0.0f, 0.0f,
        0.0f, sy, 0.0f,
        0.0f, 0.0f, 1.0f
    }};
}

Mat3 mat3_mul(Mat3 a, Mat3 b) {
    Mat3 result;
    for (int col = 0; col < 3; col++) {
        for (int row = 0; row < 3; row++) {
            result.m[col * 3 + row] =
                a.m[0 * 3 + row] * b.m[col * 3 + 0] +
                a.m[1 * 3 + row] * b.m[col * 3 + 1] +
                a.m[2 * 3 + row] * b.m[col * 3 + 2];
        }
    }
    return result;
}

Vec2 mat3_transform_point(Mat3 m, Vec2 v) {
    return (Vec2){
        m.m[0] * v.x + m.m[3] * v.y + m.m[6],
        m.m[1] * v.x + m.m[4] * v.y + m.m[7]
    };
}

Vec2 mat3_transform_vector(Mat3 m, Vec2 v) {
    return (Vec2){
        m.m[0] * v.x + m.m[3] * v.y,
        m.m[1] * v.x + m.m[4] * v.y
    };
}

float mat3_determinant(Mat3 m) {
    return m.m[0] * (m.m[4] * m.m[8] - m.m[7] * m.m[5]) -
           m.m[3] * (m.m[1] * m.m[8] - m.m[7] * m.m[2]) +
           m.m[6] * (m.m[1] * m.m[5] - m.m[4] * m.m[2]);
}

Mat3 mat3_inverse(Mat3 m) {
    float det = mat3_determinant(m);
    if (fabsf(det) < VM_EPSILON) return mat3_identity();
    float inv_det = 1.0f / det;

    Mat3 result;
    result.m[0] = (m.m[4] * m.m[8] - m.m[7] * m.m[5]) * inv_det;
    result.m[1] = (m.m[7] * m.m[2] - m.m[1] * m.m[8]) * inv_det;
    result.m[2] = (m.m[1] * m.m[5] - m.m[4] * m.m[2]) * inv_det;
    result.m[3] = (m.m[6] * m.m[5] - m.m[3] * m.m[8]) * inv_det;
    result.m[4] = (m.m[0] * m.m[8] - m.m[6] * m.m[2]) * inv_det;
    result.m[5] = (m.m[3] * m.m[2] - m.m[0] * m.m[5]) * inv_det;
    result.m[6] = (m.m[3] * m.m[7] - m.m[6] * m.m[4]) * inv_det;
    result.m[7] = (m.m[6] * m.m[1] - m.m[0] * m.m[7]) * inv_det;
    result.m[8] = (m.m[0] * m.m[4] - m.m[3] * m.m[1]) * inv_det;
    return result;
}

Mat3 mat3_transpose(Mat3 m) {
    return (Mat3){{
        m.m[0], m.m[3], m.m[6],
        m.m[1], m.m[4], m.m[7],
        m.m[2], m.m[5], m.m[8]
    }};
}

/*------------------------------------------------------------------------------
 * MAT4 IMPLEMENTATION
 *----------------------------------------------------------------------------*/

Mat4 mat4_identity(void) {
    return (Mat4){{
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    }};
}

Mat4 mat4_translation(float tx, float ty, float tz) {
    return (Mat4){{
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        tx, ty, tz, 1.0f
    }};
}

Mat4 mat4_rotation_x(float angle_rad) {
    float c = cosf(angle_rad);
    float s = sinf(angle_rad);
    return (Mat4){{
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, c, s, 0.0f,
        0.0f, -s, c, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    }};
}

Mat4 mat4_rotation_y(float angle_rad) {
    float c = cosf(angle_rad);
    float s = sinf(angle_rad);
    return (Mat4){{
        c, 0.0f, -s, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        s, 0.0f, c, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    }};
}

Mat4 mat4_rotation_z(float angle_rad) {
    float c = cosf(angle_rad);
    float s = sinf(angle_rad);
    return (Mat4){{
        c, s, 0.0f, 0.0f,
        -s, c, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    }};
}

Mat4 mat4_rotation_axis(Vec3 axis, float angle_rad) {
    Vec3 n = vec3_normalize(axis);
    float c = cosf(angle_rad);
    float s = sinf(angle_rad);
    float t = 1.0f - c;

    return (Mat4){{
        t * n.x * n.x + c,
        t * n.x * n.y + s * n.z,
        t * n.x * n.z - s * n.y,
        0.0f,

        t * n.x * n.y - s * n.z,
        t * n.y * n.y + c,
        t * n.y * n.z + s * n.x,
        0.0f,

        t * n.x * n.z + s * n.y,
        t * n.y * n.z - s * n.x,
        t * n.z * n.z + c,
        0.0f,

        0.0f, 0.0f, 0.0f, 1.0f
    }};
}

Mat4 mat4_scale(float sx, float sy, float sz) {
    return (Mat4){{
        sx, 0.0f, 0.0f, 0.0f,
        0.0f, sy, 0.0f, 0.0f,
        0.0f, 0.0f, sz, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    }};
}

Mat4 mat4_mul(Mat4 a, Mat4 b) {
    Mat4 result;
    for (int col = 0; col < 4; col++) {
        for (int row = 0; row < 4; row++) {
            result.m[col * 4 + row] =
                a.m[0 * 4 + row] * b.m[col * 4 + 0] +
                a.m[1 * 4 + row] * b.m[col * 4 + 1] +
                a.m[2 * 4 + row] * b.m[col * 4 + 2] +
                a.m[3 * 4 + row] * b.m[col * 4 + 3];
        }
    }
    return result;
}

Vec3 mat4_transform_point(Mat4 m, Vec3 v) {
    float w = m.m[3] * v.x + m.m[7] * v.y + m.m[11] * v.z + m.m[15];
    if (fabsf(w) < VM_EPSILON) w = 1.0f;
    return (Vec3){
        (m.m[0] * v.x + m.m[4] * v.y + m.m[8] * v.z + m.m[12]) / w,
        (m.m[1] * v.x + m.m[5] * v.y + m.m[9] * v.z + m.m[13]) / w,
        (m.m[2] * v.x + m.m[6] * v.y + m.m[10] * v.z + m.m[14]) / w
    };
}

Vec3 mat4_transform_vector(Mat4 m, Vec3 v) {
    return (Vec3){
        m.m[0] * v.x + m.m[4] * v.y + m.m[8] * v.z,
        m.m[1] * v.x + m.m[5] * v.y + m.m[9] * v.z,
        m.m[2] * v.x + m.m[6] * v.y + m.m[10] * v.z
    };
}

Vec4 mat4_transform(Mat4 m, Vec4 v) {
    return (Vec4){
        m.m[0] * v.x + m.m[4] * v.y + m.m[8] * v.z + m.m[12] * v.w,
        m.m[1] * v.x + m.m[5] * v.y + m.m[9] * v.z + m.m[13] * v.w,
        m.m[2] * v.x + m.m[6] * v.y + m.m[10] * v.z + m.m[14] * v.w,
        m.m[3] * v.x + m.m[7] * v.y + m.m[11] * v.z + m.m[15] * v.w
    };
}

float mat4_determinant(Mat4 m) {
    float a = m.m[0], b = m.m[1], c = m.m[2], d = m.m[3];
    float e = m.m[4], f = m.m[5], g = m.m[6], h = m.m[7];
    float i = m.m[8], j = m.m[9], k = m.m[10], l = m.m[11];
    float n = m.m[12], o = m.m[13], p = m.m[14], q = m.m[15];

    float kq_pl = k * q - p * l;
    float jq_ol = j * q - o * l;
    float jp_ok = j * p - o * k;
    float iq_nl = i * q - n * l;
    float ip_nk = i * p - n * k;
    float io_nj = i * o - n * j;

    return a * (f * kq_pl - g * jq_ol + h * jp_ok) -
           b * (e * kq_pl - g * iq_nl + h * ip_nk) +
           c * (e * jq_ol - f * iq_nl + h * io_nj) -
           d * (e * jp_ok - f * ip_nk + g * io_nj);
}

Mat4 mat4_inverse(Mat4 m) {
    float det = mat4_determinant(m);
    if (fabsf(det) < VM_EPSILON) return mat4_identity();

    float inv_det = 1.0f / det;
    Mat4 result;

    float a = m.m[0], b = m.m[1], c = m.m[2], d = m.m[3];
    float e = m.m[4], f = m.m[5], g = m.m[6], h = m.m[7];
    float i = m.m[8], j = m.m[9], k = m.m[10], l = m.m[11];
    float n = m.m[12], o = m.m[13], p = m.m[14], q = m.m[15];

    result.m[0] = (f * (k * q - p * l) - g * (j * q - o * l) + h * (j * p - o * k)) * inv_det;
    result.m[1] = -(b * (k * q - p * l) - c * (j * q - o * l) + d * (j * p - o * k)) * inv_det;
    result.m[2] = (b * (g * q - p * h) - c * (f * q - o * h) + d * (f * p - o * g)) * inv_det;
    result.m[3] = -(b * (g * l - k * h) - c * (f * l - j * h) + d * (f * k - j * g)) * inv_det;

    result.m[4] = -(e * (k * q - p * l) - g * (i * q - n * l) + h * (i * p - n * k)) * inv_det;
    result.m[5] = (a * (k * q - p * l) - c * (i * q - n * l) + d * (i * p - n * k)) * inv_det;
    result.m[6] = -(a * (g * q - p * h) - c * (e * q - n * h) + d * (e * p - n * g)) * inv_det;
    result.m[7] = (a * (g * l - k * h) - c * (e * l - i * h) + d * (e * k - i * g)) * inv_det;

    result.m[8] = (e * (j * q - o * l) - f * (i * q - n * l) + h * (i * o - n * j)) * inv_det;
    result.m[9] = -(a * (j * q - o * l) - b * (i * q - n * l) + d * (i * o - n * j)) * inv_det;
    result.m[10] = (a * (f * q - o * h) - b * (e * q - n * h) + d * (e * o - n * f)) * inv_det;
    result.m[11] = -(a * (f * l - j * h) - b * (e * l - i * h) + d * (e * j - i * f)) * inv_det;

    result.m[12] = -(e * (j * p - o * k) - f * (i * p - n * k) + g * (i * o - n * j)) * inv_det;
    result.m[13] = (a * (j * p - o * k) - b * (i * p - n * k) + c * (i * o - n * j)) * inv_det;
    result.m[14] = -(a * (f * p - o * g) - b * (e * p - n * g) + c * (e * o - n * f)) * inv_det;
    result.m[15] = (a * (f * k - j * g) - b * (e * k - i * g) + c * (e * j - i * f)) * inv_det;

    return result;
}

Mat4 mat4_transpose(Mat4 m) {
    return (Mat4){{
        m.m[0], m.m[4], m.m[8], m.m[12],
        m.m[1], m.m[5], m.m[9], m.m[13],
        m.m[2], m.m[6], m.m[10], m.m[14],
        m.m[3], m.m[7], m.m[11], m.m[15]
    }};
}

Mat4 mat4_ortho(float left, float right, float bottom, float top, float near, float far) {
    float rl = 1.0f / (right - left);
    float tb = 1.0f / (top - bottom);
    float fn = 1.0f / (far - near);

    return (Mat4){{
        2.0f * rl, 0.0f, 0.0f, 0.0f,
        0.0f, 2.0f * tb, 0.0f, 0.0f,
        0.0f, 0.0f, -2.0f * fn, 0.0f,
        -(right + left) * rl, -(top + bottom) * tb, -(far + near) * fn, 1.0f
    }};
}

Mat4 mat4_perspective(float fov_rad, float aspect, float near, float far) {
    float tan_half_fov = tanf(fov_rad * 0.5f);
    float fn = 1.0f / (far - near);

    return (Mat4){{
        1.0f / (aspect * tan_half_fov), 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f / tan_half_fov, 0.0f, 0.0f,
        0.0f, 0.0f, -(far + near) * fn, -1.0f,
        0.0f, 0.0f, -2.0f * far * near * fn, 0.0f
    }};
}

Mat4 mat4_look_at(Vec3 eye, Vec3 target, Vec3 up) {
    Vec3 f = vec3_normalize(vec3_sub(target, eye));
    Vec3 s = vec3_normalize(vec3_cross(f, up));
    Vec3 u = vec3_cross(s, f);

    return (Mat4){{
        s.x, u.x, -f.x, 0.0f,
        s.y, u.y, -f.y, 0.0f,
        s.z, u.z, -f.z, 0.0f,
        -vec3_dot(s, eye), -vec3_dot(u, eye), vec3_dot(f, eye), 1.0f
    }};
}

/*------------------------------------------------------------------------------
 * RECT IMPLEMENTATION
 *----------------------------------------------------------------------------*/

Rect rect_new(float x, float y, float width, float height) {
    return (Rect){ x, y, width, height };
}

Rect rect_from_center(float cx, float cy, float width, float height) {
    return (Rect){ cx - width * 0.5f, cy - height * 0.5f, width, height };
}

Rect rect_from_points(Vec2 p1, Vec2 p2) {
    float x = fminf(p1.x, p2.x);
    float y = fminf(p1.y, p2.y);
    return (Rect){ x, y, fabsf(p2.x - p1.x), fabsf(p2.y - p1.y) };
}

bool rect_contains_point(Rect r, Vec2 p) {
    return p.x >= r.x && p.x <= r.x + r.width &&
           p.y >= r.y && p.y <= r.y + r.height;
}

bool rect_overlaps(Rect a, Rect b) {
    return a.x < b.x + b.width && a.x + a.width > b.x &&
           a.y < b.y + b.height && a.y + a.height > b.y;
}

Rect rect_intersection(Rect a, Rect b) {
    float x1 = fmaxf(a.x, b.x);
    float y1 = fmaxf(a.y, b.y);
    float x2 = fminf(a.x + a.width, b.x + b.width);
    float y2 = fminf(a.y + a.height, b.y + b.height);

    if (x2 < x1 || y2 < y1) return rect_new(0, 0, 0, 0);
    return rect_new(x1, y1, x2 - x1, y2 - y1);
}

Rect rect_union(Rect a, Rect b) {
    float x1 = fminf(a.x, b.x);
    float y1 = fminf(a.y, b.y);
    float x2 = fmaxf(a.x + a.width, b.x + b.width);
    float y2 = fmaxf(a.y + a.height, b.y + b.height);
    return rect_new(x1, y1, x2 - x1, y2 - y1);
}

Rect rect_expand(Rect r, float amount) {
    return rect_new(r.x - amount, r.y - amount,
                    r.width + 2 * amount, r.height + 2 * amount);
}

Rect rect_translate(Rect r, Vec2 offset) {
    return rect_new(r.x + offset.x, r.y + offset.y, r.width, r.height);
}

Vec2 rect_center(Rect r) {
    return vec2_new(r.x + r.width * 0.5f, r.y + r.height * 0.5f);
}

Vec2 rect_min(Rect r) {
    return vec2_new(r.x, r.y);
}

Vec2 rect_max(Rect r) {
    return vec2_new(r.x + r.width, r.y + r.height);
}

Vec2 rect_size(Rect r) {
    return vec2_new(r.width, r.height);
}

float rect_area(Rect r) {
    return r.width * r.height;
}

float rect_perimeter(Rect r) {
    return 2.0f * (r.width + r.height);
}

/*------------------------------------------------------------------------------
 * UTILITY IMPLEMENTATION
 *----------------------------------------------------------------------------*/

float vm_clampf(float value, float min, float max) {
    return value < min ? min : (value > max ? max : value);
}

float vm_lerpf(float a, float b, float t) {
    return a + (b - a) * t;
}

float vm_inverse_lerp(float a, float b, float value) {
    if (fabsf(b - a) < VM_EPSILON) return 0.0f;
    return (value - a) / (b - a);
}

float vm_remap(float value, float from_min, float from_max, float to_min, float to_max) {
    float t = vm_inverse_lerp(from_min, from_max, value);
    return vm_lerpf(to_min, to_max, t);
}

float vm_smoothstep(float edge0, float edge1, float x) {
    float t = vm_clampf((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

float vm_smootherstep(float edge0, float edge1, float x) {
    float t = vm_clampf((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
    return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
}

int vm_sign(float x) {
    return (x > 0) - (x < 0);
}

float vm_wrap(float value, float min, float max) {
    float range = max - min;
    if (range < VM_EPSILON) return min;
    float result = fmodf(value - min, range);
    if (result < 0) result += range;
    return result + min;
}

float vm_ping_pong(float t, float length) {
    t = fmodf(t, length * 2.0f);
    return length - fabsf(t - length);
}

#endif // VEC_MATH_IMPLEMENTATION

#endif // VEC_MATH_H

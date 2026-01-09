#ifndef VECTOR_H
#define VECTOR_H

#include <SDL3/SDL.h>

typedef struct Vec2 {
    float x;
    float y;
} Vec2;

float vec_mag(Vec2 a);
float vec_angle(Vec2 a);
Vec2 vec_normalize(Vec2 a);

Vec2 vec_add(Vec2 a, Vec2 b);
Vec2 vec_sub(Vec2 a, Vec2 b);
float vec_dist(Vec2 a, Vec2 b);

Vec2 vec_scale(Vec2 a, float scalar);
Vec2 vec_rotate(Vec2 a, float theta);

float vec_dotp(Vec2 a, Vec2 b);
Vec2 vec_crossp(Vec2 a, Vec2 b);

#endif
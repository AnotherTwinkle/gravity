#include <SDL3/SDL_stdinc.h>
#include "vector.h"

float vec_mag(Vec2 a) {
	return SDL_sqrtf(a.x*a.x + a.y*a.y);
}

Vec2 vec_normalize(Vec2 a) {
	float mag = vec_mag(a);
	Vec2 res;
	res.x = a.x/mag;
	res.y = a.y/mag;

	return res;
}

float vec_angle(Vec2 a) {
	Vec2 ibasis;
	ibasis.x = 1;
	ibasis.y = 0;

	float dot = vec_dotp(a, ibasis);
	float ang_cos = dot/((float)vec_mag(a) * (float)vec_mag(ibasis));
	return SDL_acosf(ang_cos);
}

Vec2 vec_add(Vec2 a, Vec2 b) {
	Vec2 res;
	res.x = a.x + b.x;
	res.y = a.y + b.y;

	return res;
}

Vec2 vec_sub(Vec2 a, Vec2 b) {
	Vec2 res;
	res.x = a.x - b.x;
	res.y = a.y - b.y;

	return res;
}

float vec_dist(Vec2 a, Vec2 b) {
	return vec_mag(vec_sub(a, b));
}

Vec2 vec_scale(Vec2 a, float scalar) {
	Vec2 res;
	res.x = a.x * scalar;
	res.y = a.y * scalar;

	return res;
}

Vec2 vec_rotate(Vec2 a, float theta) {
	Vec2 res;
	res.x = a.x*SDL_cosf(theta) - a.y*SDL_sinf(theta);
	res.y = a.x*SDL_sinf(theta) + a.y*SDL_cosf(theta);

	return res;
}

float vec_dotp(Vec2 a, Vec2 b) {
	return a.x*b.x + a.y*b.y;
}
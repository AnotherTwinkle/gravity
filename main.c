#include "vector.h"
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_stdinc.h>
#include <stdio.h>

#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "vector.c"
#include "gfx.c"

/* We will use this renderer to draw into this window every frame. */
static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;
static Uint64 last_time = 0;

const int SCREEN_WIDTH = 1280;
const int SCREEN_HEIGHT = 960;
const float G = 200.743f;

#define TRACE_POINT_COUNT 1000

typedef struct Object 
{
    Vec2 pos;
    Vec2 velocity;
    Vec2 acc;

    float radius;
    float mass;
    int r,g,b;

    int trace_head;
    Vec2 trace_points[TRACE_POINT_COUNT];
} Object;

#define MAX_OBJECT_COUNT 16
Object OBJECTS[MAX_OBJECT_COUNT];
int cur_obj_count = 0;

Object* obj_create(float x, float y, float radius, float mass, int r, int g, int b) 
{
    Object *obj = &OBJECTS[cur_obj_count];

    obj->pos.x = x;
    obj->pos.y = y;

    obj->velocity.x = 0;
    obj->velocity.y = 0;

    obj->acc.x = 0;
    obj->acc.y = 0;

    obj->radius = radius;
    obj->mass = mass;

    obj->r = r;
    obj->g = g;
    obj->b = b;

    for (int i = 0; i < TRACE_POINT_COUNT; i++) {
        obj->trace_points[i].x = -1;
        obj->trace_points[i].y = -1;
    }
    obj->trace_head = 0;
    cur_obj_count++;

    return obj;
}

Vec2 obj_calc_acc(Object* me, Object* other) 
{
    float dist = vec_dist(me->pos, other->pos);
    Vec2 direction = vec_normalize(vec_sub(other->pos, me->pos));
    float acc = (G * other->mass) / (dist*dist);
    return vec_scale(direction, acc);
}


SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{

    SDL_SetAppMetadata("GravitySim", "1.0", "com.anothertwinkle.gravity");

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("gravity", SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_SetRenderLogicalPresentation(renderer, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX);

    last_time = SDL_GetTicks();

    float radius = 50.0f;
    float x = (float)SCREEN_WIDTH/2;
    float y = (float)SCREEN_HEIGHT/2;
    obj_create(x, y, radius, 100000, 144, 213, 255);

    x -= 150;
    y -= (float)SCREEN_HEIGHT/4;
    radius = 10.0f;

    Object* moon1 = obj_create(x, y, radius, 50, 216, 226, 232);
    moon1->velocity.x = 150;

    x -= 120;
    y -= 100;
    Object* moon2 = obj_create(x, y, radius, 100, 216, 226, 100);
    moon2->velocity.x = -100;

    x += 200;
    y += 500;
    Object* moon3 = obj_create(x, y, radius, 10, 300, 226, 100);
    moon3->velocity.x = -150;

    return SDL_APP_CONTINUE; 
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }
    return SDL_APP_CONTINUE; 
}

void PhysicsIterate(float delta)
{  
    for (int i = 0; i < cur_obj_count; i++) {
        for (int j = 0; j < cur_obj_count; j++) {
            if (i == j) continue;

            Object* me = &OBJECTS[i];
            Object* other = &OBJECTS[j];

            Vec2 me_acc = obj_calc_acc(me, other);
            me->acc = me_acc;

            Vec2 acc_scaled = vec_scale(me->acc, (float)delta);
            me->velocity = vec_add(me->velocity, acc_scaled);

            Vec2 velocity_scaled = vec_scale(me->velocity, (float)delta);
            me->pos = vec_add(me->pos, velocity_scaled);
        }
    }
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    const Uint64 now = SDL_GetTicks();
    const float delta = ((float) (now - last_time)) * 0.001f;
    PhysicsIterate(delta);
    last_time = now;

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderClear(renderer);

    for (int i = 0; i < cur_obj_count; i++) {
        Object* obj = &OBJECTS[i];

        SDL_SetRenderDrawColor(renderer, obj->r, obj->g, obj->b, SDL_ALPHA_OPAQUE);
        for (int i = 0; i < TRACE_POINT_COUNT; i++) {
            if (obj->trace_points[i].x == -1) continue;
            SDL_RenderPoint(renderer, obj->trace_points[i].x, obj->trace_points[i].y);
        }

        if (SDL_GetTicks() % 10 == 1) {
            obj->trace_points[obj->trace_head % TRACE_POINT_COUNT] = obj->pos;
            obj->trace_head++;
        }

        SDL_SetRenderDrawColor(renderer, obj->r, obj->g, obj->b, SDL_ALPHA_OPAQUE);
        RenderCircFill(renderer, obj->pos.x, obj->pos.y, obj->radius);


        Vec2 accd = vec_add(vec_scale(obj->acc, 0.01f), obj->pos);
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, SDL_ALPHA_OPAQUE);
        SDL_RenderLine(renderer, obj->pos.x, obj->pos.y, accd.x, accd.y);

        Vec2 veld = vec_add(vec_scale(obj->velocity, 0.02f), obj->pos);
        SDL_SetRenderDrawColor(renderer, 0, 0, 255, SDL_ALPHA_OPAQUE);
        SDL_RenderLine(renderer, obj->pos.x, obj->pos.y, veld.x, veld.y);
    }

    SDL_RenderPresent(renderer);

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{

}


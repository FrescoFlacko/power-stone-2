/* @unit 0c04f8c4-0c050c24 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_main_state.h"
/* Route scene: light the sprite for the current route leg, slide it between the two route points over 100 frames,
   and fade the scene marker in and out. */
typedef ModelPart Sprite;
typedef struct Object {
    char pad0[20];
    signed char phase;
    signed char fade;
    char pad16[6];
    short step;
    short timer;
    char pad20[0xa8 - 0x20];
    signed char shown;
    char pada9[7];
    float alpha;
    char padb4[0xc4 - 0xb4];
    Sprite *child[12];
} Object;
extern GameState game_state;
extern Vec3 route_map_place_positions[9];
#define STAGE game_state
#define PLACES route_map_place_positions
void object_destroy_and_unlink(void *);

void scene_tick_route_sprite_motion(Object *e)
{
    Sprite *s;
    int i;
    switch (e->phase) {
    case 0: {
        unsigned int child_bytes;
        i = 0;
        child_bytes = sizeof(e->child);
        goto clear_test;
        do {
            Sprite *child = *(Sprite **)((char *)&e->child[0] + i);
            i = i + sizeof(Sprite *);
            child->active = 0;
        clear_test:;
        } while ((unsigned int)i < child_bytes);
    }
        switch (STAGE.difficulty) {
        case 4:
            if (STAGE.choice_bits & 8) {
                s = e->child[11];
                goto light_child;
            }
            s = e->child[10];
            goto light_child;
        case 3:
            if (STAGE.choice_bits & 8) {
                s = e->child[9];
                goto light_child;
            }
            s = e->child[8];
            goto light_child;
        case 2:
            if (STAGE.choice_bits & 2)
                s = e->child[7];
            else {
                s = e->child[6];
                goto light_child;
            }
            goto light_child;
        case 1:
            if (STAGE.choice_bits & 1) {
                if (STAGE.choice_bits & 2) {
                    s = e->child[5];
                    goto light_child;
                } else
                    s = e->child[4];
                goto light_child;
            }
            if (STAGE.choice_bits & 2) {
                s = e->child[3];
                goto light_child;
            }
            s = e->child[2];
            goto light_child;
        case 0:
            if (STAGE.choice_bits & 1) {
                s = e->child[1];
                goto light_child;
            } else {
                s = e->child[0];
                goto light_child;
            }
        light_child:
            s->active = 1;
            break;
        }
        e->step = 0;
        e->phase++;
    case 1:
        switch (STAGE.difficulty) {
        case 0:
            if (!(STAGE.choice_bits & 1)) {
                s = e->child[0];
                s->position.x =
                    PLACES[0].x + (PLACES[1].x - PLACES[0].x) * e->step / 100.0f - 150.0f;
                s->position.y = PLACES[0].y + (PLACES[1].y - PLACES[0].y) * e->step / 100.0f;
            } else {
                s = e->child[1];
                s->position.x =
                    PLACES[0].x + (PLACES[2].x - PLACES[0].x) * e->step / 100.0f - 150.0f;
                s->position.y = PLACES[0].y + (PLACES[2].y - PLACES[0].y) * e->step / 100.0f;
            }
            break;
        case 1:
            if (!(STAGE.choice_bits & 1)) {
                if (!(STAGE.choice_bits & 2)) {
                    s = e->child[2];
                    s->position.x =
                        PLACES[1].x + (PLACES[3].x - PLACES[1].x) * e->step / 100.0f - 150.0f;
                    s->position.y = PLACES[1].y + (PLACES[3].y - PLACES[1].y) * e->step / 100.0f;
                } else {
                    s = e->child[3];
                    s->position.x =
                        PLACES[1].x + (PLACES[4].x - PLACES[1].x) * e->step / 100.0f - 150.0f;
                    s->position.y = PLACES[1].y + (PLACES[4].y - PLACES[1].y) * e->step / 100.0f;
                }
            } else {
                if (!(STAGE.choice_bits & 2)) {
                    s = e->child[4];
                    s->position.x =
                        PLACES[2].x + (PLACES[3].x - PLACES[2].x) * e->step / 100.0f - 150.0f;
                    s->position.y = PLACES[2].y + (PLACES[3].y - PLACES[2].y) * e->step / 100.0f;
                } else {
                    s = e->child[5];
                    s->position.x =
                        PLACES[2].x + (PLACES[4].x - PLACES[2].x) * e->step / 100.0f - 150.0f;
                    s->position.y = PLACES[2].y + (PLACES[4].y - PLACES[2].y) * e->step / 100.0f;
                }
            }
            break;
        case 2:
            if (!(STAGE.choice_bits & 2)) {
                s = e->child[6];
                s->position.x =
                    PLACES[3].x + (PLACES[5].x - PLACES[3].x) * e->step / 100.0f - 150.0f;
                s->position.y = PLACES[3].y + (PLACES[5].y - PLACES[3].y) * e->step / 100.0f;
            } else {
                s = e->child[7];
                s->position.x =
                    PLACES[4].x + (PLACES[5].x - PLACES[4].x) * e->step / 100.0f - 150.0f;
                s->position.y = PLACES[4].y + (PLACES[5].y - PLACES[4].y) * e->step / 100.0f;
            }
            break;
        case 3:
            if (!(STAGE.choice_bits & 8)) {
                s = e->child[8];
                s->position.x =
                    PLACES[5].x + (PLACES[6].x - PLACES[5].x) * e->step / 100.0f - 150.0f;
                s->position.y = PLACES[5].y + (PLACES[6].y - PLACES[5].y) * e->step / 100.0f;
            } else {
                s = e->child[9];
                s->position.x =
                    PLACES[5].x + (PLACES[7].x - PLACES[5].x) * e->step / 100.0f - 150.0f;
                s->position.y = PLACES[5].y + (PLACES[7].y - PLACES[5].y) * e->step / 100.0f;
            }
            break;
        case 4:
            if (!(STAGE.choice_bits & 8)) {
                s = e->child[10];
                s->position.x =
                    PLACES[6].x + (PLACES[8].x - PLACES[6].x) * e->step / 100.0f - 150.0f;
                s->position.y = PLACES[6].y + (PLACES[8].y - PLACES[6].y) * e->step / 100.0f;
            } else {
                s = e->child[11];
                s->position.x =
                    PLACES[7].x + (PLACES[8].x - PLACES[7].x) * e->step / 100.0f - 150.0f;
                s->position.y = PLACES[7].y + (PLACES[8].y - PLACES[7].y) * e->step / 100.0f;
            }
            break;
        }
        if (e->step++ == 100)
            e->phase = 0;
        break;
    case 2:
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
    {
        const float alpha_step = 0.05f;
        switch (e->fade) {
        case 0:
            e->shown = 1;
            e->alpha = 0.0f;
            e->timer = 180;
            e->fade++;
        case 1:
            if (--e->timer == 0) {
                e->timer = 20;
                e->fade++;
            }
            break;
        case 2:
            e->alpha += alpha_step;
            if (--e->timer == 0) {
                e->timer = 120;
                e->fade++;
            }
            break;
        case 3:
            if (--e->timer == 0) {
                e->timer = 20;
                e->fade++;
            }
            break;
        case 4:
            e->alpha -= alpha_step;
            if (--e->timer == 0) {
                e->timer = 60;
                e->fade++;
            }
            break;
        default:
            object_destroy_and_unlink(e);
            break;
        }
    }
}

/* Route scene sprites: two constructors place twelve route sprites from the route point, angle and scale
   tables; the growth tick scales the sprites of the current route leg and fades the group in and out. */
typedef struct Marker {
    signed char visible;
    char pad1[5];
    short frames;
    char pad8[108 - 8];
    Vec3 pos;
    char pad78[128 - 120];
    int angle;
    char pad84[4];
    float scale;
} Marker;
typedef struct Route Route;
struct Route {
    signed char list, kind;
    char pad2[2];
    void (*update)(Route *);
    char pad8[20 - 8];
    signed char phase, fade;
    char pad16[28 - 22];
    short timer, wait;
    char pad20[40 - 32];
    Vec3 pos;
    char pad34[64 - 52];
    Vec3 scale;
    char pad4c[168 - 76];
    signed char shown, layer;
    char padaa[2];
    short model;
    char padae[2];
    float alpha;
    char padb4[196 - 180];
    struct {
        Marker *m[12];
    } ch;
};
extern int route_map_sprite_degrees[];
extern float route_map_sprite_scales[];
extern int common_model_bank;
extern Route *object_create_with_initializer(int, int, int);
extern void model_bank_bind_single_part(Marker *, int, int, int);
void scene_tick_route_sprite_growth(Route *);

#define DEGREES route_map_sprite_degrees
#define SCALES route_map_sprite_scales

#define SPRITE(i, f, n)                                      \
    s = e->ch.m[i];                                          \
    model_bank_bind_single_part(s, 0, f, common_model_bank); \
    s->visible = 1;                                          \
    s->frames = n
#define AT(q, d)                \
    s->pos.x = (q).x + -150.0f; \
    s->pos.y = (q).y;           \
    s->pos.z = d
#define ATP(n, d)                             \
    s->pos.x = (p = &PLACES[n])->x + -150.0f; \
    s->pos.y = p->y;                          \
    s->pos.z = d
#define TURN(i) s->angle = DEGREES[i] * 65536.0f / 360.0f

void scene_spawn_route_motion_sprites(void)
{
    Route *e;
    Marker *s;
    Vec3 *p;
    float depth;
    if ((e = object_create_with_initializer(8, 0, 12)) == 0)
        return;
    e->kind = -1;
    e->update = (void (*)(Route *))scene_tick_route_sprite_motion;
    e->model = 1055;
    e->layer = 33;
    e->pos.x /= 64.0f;
    e->pos.y /= 64.0f;
    e->pos.z = -10.0f;
    e->scale.x = e->scale.y = 0.015625f;
    e->scale.z = 1.5625e-7f;
    e->pos.x += 2.34375f;
    SPRITE(0, 4, 15);
    s->pos.x = (p = &PLACES[0])->x + -150.0f;
    s->pos.y = p->y;
    s->pos.z = (depth = 40000.0f);
    s->angle = DEGREES[0] * 65536.0f / 360.0f;
    SPRITE(1, 4, 15);
    s->pos.x = (*p).x + -150.0f;
    s->pos.y = (*p).y;
    s->pos.z = depth;
    s->angle = DEGREES[1] * 65536.0f / 360.0f;
    SPRITE(2, 4, 15);
    s->pos.x = (p = &PLACES[1])->x + -150.0f;
    s->pos.y = p->y;
    s->pos.z = depth;
    s->angle = DEGREES[2] * 65536.0f / 360.0f;
    SPRITE(3, 4, 15);
    s->pos.x = (*p).x + -150.0f;
    s->pos.y = (*p).y;
    s->pos.z = depth;
    s->angle = DEGREES[3] * 65536.0f / 360.0f;
    SPRITE(4, 4, 15);
    s->pos.x = (p = &PLACES[2])->x + -150.0f;
    s->pos.y = p->y;
    s->pos.z = depth;
    s->angle = DEGREES[4] * 65536.0f / 360.0f;
    SPRITE(5, 4, 15);
    s->pos.x = (*p).x + -150.0f;
    s->pos.y = (*p).y;
    s->pos.z = depth;
    s->angle = DEGREES[5] * 65536.0f / 360.0f;
    SPRITE(6, 4, 15);
    s->pos.x = (p = &PLACES[3])->x + -150.0f;
    s->pos.y = p->y;
    s->pos.z = depth;
    s->angle = DEGREES[6] * 65536.0f / 360.0f;
    SPRITE(7, 4, 15);
    s->pos.x = (p = &PLACES[4])->x + -150.0f;
    s->pos.y = p->y;
    s->pos.z = depth;
    s->angle = DEGREES[7] * 65536.0f / 360.0f;
    SPRITE(8, 4, 15);
    s->pos.x = (p = &PLACES[5])->x + -150.0f;
    s->pos.y = p->y;
    s->pos.z = depth;
    s->angle = DEGREES[8] * 65536.0f / 360.0f;
    SPRITE(9, 4, 15);
    s->pos.x = (*p).x + -150.0f;
    s->pos.y = (*p).y;
    s->pos.z = depth;
    s->angle = DEGREES[9] * 65536.0f / 360.0f;
    SPRITE(10, 4, 15);
    s->pos.x = (p = &PLACES[6])->x + -150.0f;
    s->pos.y = p->y;
    s->pos.z = depth;
    s->angle = DEGREES[10] * 65536.0f / 360.0f;
    SPRITE(11, 4, 15);
    s->pos.x = (p = &PLACES[7])->x + -150.0f;
    s->pos.y = p->y;
    s->pos.z = depth;
    s->angle = DEGREES[11] * 65536.0f / 360.0f;
}

#define GROW(i) e->ch.m[i]->scale = SCALES[i] * e->timer / 100.0f

void scene_tick_route_sprite_growth(Route *e)
{
    Marker *s;
    int i;
    switch (e->phase) {
    case 0:
        e->shown = 1;
        for (i = 0; i < 12; i++) {
            s = e->ch.m[i];
            s->scale = 0.0f;
        }
        switch (STAGE.difficulty) {
        case 4:
            if (STAGE.choice_bits & 8) {
                s = e->ch.m[9];
                s->scale = SCALES[9] * e->timer / 100.0f;
            } else {
                s = e->ch.m[8];
                s->scale = SCALES[8] * e->timer / 100.0f;
            }
        case 3:
            if (STAGE.choice_bits & 2) {
                s = e->ch.m[7];
                s->scale = SCALES[7] * e->timer / 100.0f;
            } else {
                s = e->ch.m[6];
                s->scale = SCALES[6] * e->timer / 100.0f;
            }
        case 2:
            if (STAGE.choice_bits & 1) {
                if (STAGE.choice_bits & 2) {
                    s = e->ch.m[5];
                    s->scale = SCALES[5] * e->timer / 100.0f;
                } else {
                    s = e->ch.m[4];
                    s->scale = SCALES[4] * e->timer / 100.0f;
                }
            } else {
                if (STAGE.choice_bits & 2) {
                    s = e->ch.m[3];
                    s->scale = SCALES[3] * e->timer / 100.0f;
                } else {
                    s = e->ch.m[2];
                    s->scale = SCALES[2] * e->timer / 100.0f;
                }
            }
        case 1:
            if (STAGE.choice_bits & 1) {
                s = e->ch.m[1];
                s->scale = SCALES[1] * e->timer / 100.0f;
            } else {
                s = e->ch.m[0];
                s->scale = SCALES[0] * e->timer / 100.0f;
            }
        case 0:
            break;
        }
        e->timer = 0;
        e->phase++;
    case 1:
        switch (STAGE.difficulty) {
        case 0:
            if (!(STAGE.choice_bits & 1)) {
                s = e->ch.m[0];
                s->scale = SCALES[0] * e->timer / 100.0f;
            } else {
                s = e->ch.m[1];
                s->scale = SCALES[1] * e->timer / 100.0f;
            }
            break;
        case 1:
            if (!(STAGE.choice_bits & 1)) {
                if (!(STAGE.choice_bits & 2)) {
                    s = e->ch.m[2];
                    s->scale = SCALES[2] * e->timer / 100.0f;
                } else {
                    s = e->ch.m[3];
                    s->scale = SCALES[3] * e->timer / 100.0f;
                }
            } else {
                if (!(STAGE.choice_bits & 2)) {
                    s = e->ch.m[4];
                    s->scale = SCALES[4] * e->timer / 100.0f;
                } else {
                    s = e->ch.m[5];
                    s->scale = SCALES[5] * e->timer / 100.0f;
                }
            }
            break;
        case 2:
            if (!(STAGE.choice_bits & 2)) {
                s = e->ch.m[6];
                s->scale = SCALES[6] * e->timer / 100.0f;
            } else {
                s = e->ch.m[7];
                s->scale = SCALES[7] * e->timer / 100.0f;
            }
            break;
        case 3:
            if (!(STAGE.choice_bits & 8)) {
                s = e->ch.m[8];
                s->scale = SCALES[8] * e->timer / 100.0f;
            } else {
                s = e->ch.m[9];
                s->scale = SCALES[9] * e->timer / 100.0f;
            }
            break;
        case 4:
            if (!(STAGE.choice_bits & 8)) {
                s = e->ch.m[10];
                s->scale = SCALES[10] * e->timer / 100.0f;
            } else {
                s = e->ch.m[11];
                s->scale = SCALES[11] * e->timer / 100.0f;
            }
            break;
        }
        if (e->timer++ == 100)
            e->phase = 0;
        break;
    case 2:
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
    switch (e->fade) {
    case 0:
        e->shown = 1;
        e->alpha = 0.0f;
        e->wait = 180;
        e->fade++;
    case 1:
        if (--e->wait == 0) {
            e->wait = 20;
            e->fade++;
        }
        break;
    case 2:
        e->alpha += 0.05f;
        if (--e->wait == 0) {
            e->wait = 120;
            e->fade++;
        }
        break;
    case 3:
        if (--e->wait == 0) {
            e->wait = 20;
            e->fade++;
        }
        break;
    case 4:
        e->alpha -= 0.05f;
        if (--e->wait == 0) {
            e->wait = 60;
            e->fade++;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void scene_spawn_route_growth_sprites(void)
{
    Route *e;
    Marker *s;
    Vec3 *p;
    float depth;
    if ((e = object_create_with_initializer(8, 0, 12)) == 0)
        return;
    e->update = scene_tick_route_sprite_growth;
    e->kind = -1;
    e->model = 1055;
    e->layer = 33;
    e->pos.x /= 64.0f;
    e->pos.y /= 64.0f;
    e->pos.z = -10.0f;
    e->scale.x = e->scale.y = 0.015625f;
    e->scale.z = 1.5625e-7f;
    e->pos.x += 2.34375f;
    SPRITE(0, 5, 31);
    s->pos.x = (p = &PLACES[0])->x + -150.0f;
    s->pos.y = p->y;
    s->pos.z = (depth = 30000.0f);
    s->angle = DEGREES[0] * 65536.0f / 360.0f;
    s->scale = SCALES[0];
    SPRITE(1, 5, 31);
    s->pos.x = (*p).x + -150.0f;
    s->pos.y = (*p).y;
    s->pos.z = depth;
    s->angle = DEGREES[1] * 65536.0f / 360.0f;
    s->scale = SCALES[1];
    SPRITE(2, 5, 31);
    s->pos.x = (p = &PLACES[1])->x + -150.0f;
    s->pos.y = p->y;
    s->pos.z = depth;
    s->angle = DEGREES[2] * 65536.0f / 360.0f;
    s->scale = SCALES[2];
    SPRITE(3, 5, 31);
    s->pos.x = (*p).x + -150.0f;
    s->pos.y = (*p).y;
    s->pos.z = depth;
    s->angle = DEGREES[3] * 65536.0f / 360.0f;
    s->scale = SCALES[3];
    SPRITE(4, 5, 31);
    s->pos.x = (p = &PLACES[2])->x + -150.0f;
    s->pos.y = p->y;
    s->pos.z = depth;
    s->angle = DEGREES[4] * 65536.0f / 360.0f;
    s->scale = SCALES[4];
    SPRITE(5, 5, 31);
    s->pos.x = (*p).x + -150.0f;
    s->pos.y = (*p).y;
    s->pos.z = depth;
    s->angle = DEGREES[5] * 65536.0f / 360.0f;
    s->scale = SCALES[5];
    SPRITE(6, 5, 31);
    s->pos.x = (p = &PLACES[3])->x + -150.0f;
    s->pos.y = p->y;
    s->pos.z = depth;
    s->angle = DEGREES[6] * 65536.0f / 360.0f;
    s->scale = SCALES[6];
    SPRITE(7, 5, 31);
    s->pos.x = (p = &PLACES[4])->x + -150.0f;
    s->pos.y = p->y;
    s->pos.z = depth;
    s->angle = DEGREES[7] * 65536.0f / 360.0f;
    s->scale = SCALES[7];
    SPRITE(8, 5, 31);
    s->pos.x = (p = &PLACES[5])->x + -150.0f;
    s->pos.y = p->y;
    s->pos.z = depth;
    s->angle = DEGREES[8] * 65536.0f / 360.0f;
    s->scale = SCALES[8];
    SPRITE(9, 5, 31);
    s->pos.x = (*p).x + -150.0f;
    s->pos.y = (*p).y;
    s->pos.z = depth;
    s->angle = DEGREES[9] * 65536.0f / 360.0f;
    s->scale = SCALES[9];
    SPRITE(10, 5, 31);
    s->pos.x = (p = &PLACES[6])->x + -150.0f;
    s->pos.y = p->y;
    s->pos.z = depth;
    s->angle = DEGREES[10] * 65536.0f / 360.0f;
    s->scale = SCALES[10];
    SPRITE(11, 5, 31);
    s->pos.x = (p = &PLACES[7])->x + -150.0f;
    s->pos.y = p->y;
    s->pos.z = depth;
    s->angle = DEGREES[11] * 65536.0f / 360.0f;
    s->scale = SCALES[11];
}

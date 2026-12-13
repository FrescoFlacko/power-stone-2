/* @unit 0c095a1c-0c096bd0 @fill 00 -extra=a=400 */
#include "ps2_object.h"
#include "ps2_math.h"
#include "ps2_render.h"
extern unsigned char anim_channels_update_playback(void *);
extern void anim_apply_root_motion_delta(void *);
extern void actor_set_animation_pair(void *, int, int, int, int, int, int);
extern void actor_turn_toward_goal_point(void *, int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void vector3_add_in_place(void *, void *);
extern void player_sfx_play(int, int);
extern int actor_landing_check(void *, int, int);
extern void actor_return_to_neutral(void *);
typedef struct {
    char pad0[6];
    short flags;
    char pad8[0x80];
    float sy, sz;
    char pad90[4];
    float bend, twist, pitch, roll;
} ReversePart;

typedef struct {
    char mode;
    signed char player;
    char pad02[0x14];
    signed char phase;
    char pad17[5];
    short timer;
    char pad1e[0x0e];
    float height;
    char pad30[8];
    int heading;
    char pad3c[0x10];
    float vx, vy, vz, ax, ay, az;
    char pad64[0x60];
    ReversePart *parts[21];
    ReversePart *animation_parts[2];
    char pad120[0x326];
    signed char turn_active, reverse_active;
} ReverseActor;


void actor_begin_reverse_launch(ReverseActor *actor)
{
    if (anim_channels_update_playback(actor)) {
        actor_set_animation_pair(actor, actor->player, 2, 16, actor->player, 2, 16);
        actor->animation_parts[0]->pitch = actor->animation_parts[0]->roll =
            actor->animation_parts[1]->pitch = actor->animation_parts[1]->roll = 1.0f;
        actor->animation_parts[0]->bend = actor->animation_parts[1]->bend =
            actor->animation_parts[0]->twist = actor->animation_parts[1]->twist = 1.0f;
        actor->turn_active = 1;
        actor->reverse_active = 1;
        actor->heading = (unsigned short)(actor->heading + 0x8000);
        actor_turn_toward_goal_point(actor, 0x4000);
        actor->vx = math_cos_angle16(-actor->heading + 0x14000) * 10.0f;
        actor->vy = 0.0f;
        actor->vz = math_sin_angle16(-actor->heading + 0x14000) * 10.0f;
        actor->ax = actor->ay = actor->az = 0.0f;
        actor->height += 200.0f;
        actor->parts[11]->flags = 31;
        actor->parts[12]->flags = 31;
        actor->parts[7]->flags = 31;
        actor->parts[8]->flags = 31;
        actor->parts[11]->sy = 1.0f;
        actor->parts[12]->sz = 1.0f;
        actor->parts[7]->sy = 1.0f;
        actor->parts[8]->sz = 1.0f;
        actor->timer = 7;
        actor->phase++;
    }
    anim_apply_root_motion_delta(actor);
}


typedef ModelPart ActorNode;

typedef struct {
    char pad[0x2c];
    ActorNode *front, *back;
} ActorNodes;

typedef struct {
    char pad0;
    signed char slot;
    char pad02[0x14];
    signed char phase;
    char pad17[5];
    short timer;
    char pad1e[10];
    Vec3 position;
    char pad34[0x18];
    Vec3 velocity, acceleration;
    char pad64[0x60];
    ActorNodes nodes;
} OpeningActor;


void actor_opening_stretch_cue(OpeningActor *actor)
{
    anim_channels_update_playback(actor);
    vector3_add_in_place(&actor->position, &actor->velocity);
    vector3_add_in_place(&actor->velocity, &actor->acceleration);
    if (--actor->timer == 0) {
        player_sfx_play(actor->slot, 7);
        actor->timer = 2;
        actor->phase++;
    }
}

void actor_opening_stretch_grow(OpeningActor *actor)
{
    anim_channels_update_playback(actor);
    vector3_add_in_place(&actor->position, &actor->velocity);
    vector3_add_in_place(&actor->velocity, &actor->acceleration);
    {
        ActorNodes *nodes;
        actor->nodes.front->scale.y += 1.5f;
        nodes = &actor->nodes;
        nodes->back->scale.z = 1.0f / nodes->front->scale.y;
    }
    if (--actor->timer == 0) {
        actor->timer = 4;
        actor->phase++;
    }
}

void actor_opening_stretch_hold(OpeningActor *actor)
{
    anim_channels_update_playback(actor);
    vector3_add_in_place(&actor->position, &actor->velocity);
    vector3_add_in_place(&actor->velocity, &actor->acceleration);
    if (--actor->timer == 0) {
        actor->timer = 2;
        actor->phase++;
    }
}

void actor_opening_stretch_shrink(OpeningActor *actor)
{
    anim_channels_update_playback(actor);
    vector3_add_in_place(&actor->position, &actor->velocity);
    vector3_add_in_place(&actor->velocity, &actor->acceleration);
    {
        ActorNodes *nodes;
        actor->nodes.front->scale.y -= 1.5f;
        nodes = &actor->nodes;
        nodes->back->scale.z = 1.0f / nodes->front->scale.y;
    }
    if (--actor->timer == 0) {
        player_sfx_play(actor->slot, 7);
        actor->timer = 2;
        actor->phase++;
    }
}
/* Motion steps that integrate the actor and stretch or shrink the trail part pair on a short countdown. */
typedef ModelPart Part7Model;
typedef struct Part7Actor {
    signed char tag, player;
    char pad2[20];
    signed char step;
    char pad17[28 - 23];
    short timer;
    char pad1e[0x28 - 0x1e];
    Vec3 position;
    char pad34[0x4c - 0x34];
    Vec3 velocity, acceleration;
    char pad64[0xc4 - 0x64];
    Part7Model *parts[9];
} Part7Actor;

void actor_part7_stretch_grow(Part7Actor *p)
{
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    p->parts[7]->scale.y += 1.5f;
    p->parts[8]->scale.z = 1.0f / p->parts[7]->scale.y;
    if (--p->timer == 0) {
        p->timer = 4;
        p->step++;
    }
}

void actor_part7_stretch_hold(Part7Actor *p)
{
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (--p->timer == 0) {
        p->timer = 2;
        p->step++;
    }
}

void actor_part7_stretch_shrink(Part7Actor *p)
{
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    p->parts[7]->scale.y -= 1.5f;
    p->parts[8]->scale.z = 1.0f / p->parts[7]->scale.y;
    if (--p->timer == 0) {
        p->timer = 2;
        p->step++;
    }
}

void actor_part7_stretch_cue(Part7Actor *p)
{
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (--p->timer == 0) {
        player_sfx_play(p->player, 7);
        p->timer = 2;
        p->step++;
    }
}
/* Motion steps that integrate the actor and stretch or shrink the second trail pair, then play animation 17. */
typedef struct Part11Model {
    char pad0[0x84];
    float sx, sy, sz;
    char pad90[4];
    float blend94, blend98, blend9c, blenda0;
} Part11Model;
typedef struct Part11Actor {
    signed char tag, player;
    char pad2[20];
    signed char step;
    char pad17[28 - 23];
    short timer;
    char pad1e[0x28 - 0x1e];
    Vec3 position;
    char pad34[0x4c - 0x34];
    Vec3 velocity, acceleration;
    char pad64[0xc4 - 0x64];
    Part11Model *parts[13];
    char padf8[0x118 - 0xf8];
    Part11Model *models[2];
} Part11Actor;

void actor_part11_stretch_grow(Part11Actor *p)
{
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    p->parts[11]->sy += 1.5f;
    p->parts[12]->sz = 1.0f / p->parts[11]->sy;
    if (--p->timer == 0) {
        p->timer = 4;
        p->step++;
    }
}

void actor_part11_stretch_hold(Part11Actor *p)
{
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (--p->timer == 0) {
        p->timer = 2;
        p->step++;
    }
}

void actor_part11_stretch_shrink_anim17(Part11Actor *p)
{
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    p->parts[11]->sy -= 1.5f;
    p->parts[12]->sz = 1.0f / p->parts[11]->sy;
    if (--p->timer == 0) {
        actor_set_animation_pair(p, p->player, 2, 17, p->player, 2, 17);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->step++;
    }
}
/* Fall until the animation ends or the ground is hit, then slide with drag and turn around before recovering. */

void actor_fall_until_anim_or_ground(ObjectHead *p)
{
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (anim_channels_update_playback(p) || actor_landing_check(p, 0, 0)) {
        p->acceleration.y = -1.5f;
        p->step++;
    }
}

void actor_drag_then_turn_back(ObjectHead *p)
{
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    p->velocity.x -= p->velocity.x / 10.0f;
    p->velocity.z -= p->velocity.z / 10.0f;
    if (anim_channels_update_playback(p)) {
        p->rotation.y = (unsigned short)(p->rotation.y + 0x8000);
        actor_return_to_neutral(p);
    }
}

void actor_reverse_launch_dispatch(Part7Actor *p)
{
    switch (p->step) {
    case 0:
        actor_begin_reverse_launch((void *)p);
        break;
    case 1:
        actor_opening_stretch_cue((void *)p);
        break;
    case 2:
        actor_opening_stretch_grow((void *)p);
        break;
    case 3:
        actor_opening_stretch_hold((void *)p);
        break;
    case 4:
        actor_opening_stretch_shrink((void *)p);
        break;
    case 5:
        actor_part7_stretch_grow(p);
        break;
    case 6:
        actor_part7_stretch_hold(p);
        break;
    case 7:
        actor_part7_stretch_shrink(p);
        break;
    case 8:
        actor_part7_stretch_cue(p);
        break;
    case 9:
        actor_part11_stretch_grow((void *)p);
        break;
    case 10:
        actor_part11_stretch_hold((void *)p);
        break;
    case 11:
        actor_part11_stretch_shrink_anim17((void *)p);
        break;
    case 12:
        actor_fall_until_anim_or_ground((void *)p);
        break;
    case 13:
        actor_drag_then_turn_back((void *)p);
        break;
    }
}

extern unsigned char anim_channels_update_playback(void *);
extern void actor_set_animation_pair(void *, int, int, int, int, int, int);
extern int actor_heading_to_goal_point(void *);
extern void actor_turn_toward_goal_point(void *, int);
extern void actor_launch_ballistic_to_target(void *, float, float, float, float);
extern int actor_find_tagged_opponent_b(void *);
extern int actor_landing_check(void *, int, int);
extern void vector3_add_in_place(void *, void *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void actor_set_action(void *, int, int);
extern void actor_return_to_neutral(void *);
extern int item_check_player_interaction(void *, int, void *);
extern int vec_heading_toward(void *, void *);
extern void matrix_extract_origin_thunk(void *, void *);
extern void smoke_puff_spawn_colored_single(int, void *);
extern void actor_push_along_heading(void *, float, signed char);
extern int actor_align_position_to_pole(void *, float);
extern void actor_select_player_animation(void *, int);
/* Merged sections of one original file; each keeps its accepted local types. */
#define Model Model_s0
#define Actor Actor_s0
#define Object Object_s0
#define ActorSlot ActorSlot_s0
typedef ModelBlend Model;
typedef struct Actor Actor;
struct Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char subphase, phase, b23;
    char pad24[4];
    short timer, w30;
    char pad32[8];
    Vec3 position;
    int pitch, heading, spin;
    char pad64[12];
    Vec3 velocity, acceleration;
    char pad100[180];
    Model *models[2];
    char pad288[17];
    signed char hit;
};

void actor_crouch_launch_begin(Actor *p)
{
    actor_set_animation_pair(p, p->player, 2, 9, p->player, 2, 9);
    anim_channels_update_playback(p);
    p->timer = 20;
}

void actor_crouch_launch_tick(Actor *p)
{
    anim_channels_update_playback(p);
    if (--p->timer <= 0) {
        p->heading = actor_heading_to_goal_point(p);
        actor_turn_toward_goal_point(p, 0x4000);
        actor_launch_ballistic_to_target(p, 35.0f, -3.5f, 500.0f, 100.0f);
        actor_set_animation_pair(p, p->player, 2, 10, p->player, 2, 10);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->hit = 0;
        p->timer = 10;
        p->phase++;
    }
}

/* Airborne hit tick: integrate motion, then land on contact or start the falling move when descending. */
void actor_airborne_hit_tick(Actor *a)
{
    anim_channels_update_playback(a);
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
    if (a->hit && actor_find_tagged_opponent_b(a)) {
        a->hit = 0;
        actor_set_animation_pair(a, a->player, 2, 12, a->player, 2, 12);
        a->models[0]->blend9c = a->models[0]->blenda0 = a->models[1]->blend9c =
            a->models[1]->blenda0 = 1.0f;
        a->models[0]->blend94 = a->models[1]->blend94 = a->models[0]->blend98 =
            a->models[1]->blend98 = 1.0f;
        a->phase++;
    } else if (a->velocity.y < 0.0f && actor_landing_check(a, 0, 0)) {
        actor_set_animation_pair(a, a->player, 2, 11, a->player, 2, 11);
        a->models[0]->blend9c = a->models[0]->blenda0 = a->models[1]->blend9c =
            a->models[1]->blenda0 = 1.0f;
        a->models[0]->blend94 = a->models[1]->blend94 = a->models[0]->blend98 =
            a->models[1]->blend98 = 1.0f;
        a->phase = 4;
    }
}

void actor_hop_arc_launch(Actor *a)
{
    if (((unsigned char)anim_channels_update_playback(a)) != 0) {
        actor_set_animation_pair(a, a->player, 2, 13, a->player, 2, 13);
        {
            Model **models = a->models;
            register Model *first = models[0];
            first->blend9c = first->blenda0 = models[1]->blend9c = models[1]->blenda0 = 1.0f;
        }
        {
            register Model **models = a->models;
            Model *first = models[0];
            first->blend94 = models[1]->blend94 = first->blend98 = models[1]->blend98 = 1.0f;
        }
        a->velocity.x = -(5.0f * math_cos_angle16(0x14000 + (-a->heading)));
        a->velocity.z = -(math_sin_angle16(0x14000 + (-a->heading)) * 5.0f);
        a->velocity.y = 20.0f;
        a->acceleration.y = -1.0f;
        a->acceleration.x = a->acceleration.z = 0.0f;
        a->phase++;
    }
}

void actor_hop_arc_fall_until_land(Actor *a)
{
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
    anim_channels_update_playback(a);
    if (a->velocity.y < 0.0f) {
        if (actor_landing_check(a, 0, 0)) {
            actor_set_action(a, 6, 0);
            a->phase += 1;
        }
    }
}

void actor_hop_arc_finish(Actor *a)
{
    if (((unsigned char)anim_channels_update_playback(a)) != 0)
        actor_return_to_neutral(a);
}

void actor_crouch_hop_dispatch(Actor *a)
{
    switch (a->phase) {
    case 0:
        actor_crouch_launch_tick(a);
        return;
    case 1:
        actor_airborne_hit_tick(a);
        return;
    case 2:
        actor_hop_arc_launch(a);
        return;
    case 3:
        actor_hop_arc_fall_until_land(a);
        return;
    case 4:
        actor_hop_arc_finish(a);
        return;
    }
}
#undef Model
#undef Actor
#undef Object
#undef ActorSlot

#define Model Model_s1
#define Actor Actor_s1
#define Object Object_s1
#define ActorSlot ActorSlot_s1
typedef struct Object {
    char pad0[28];
    short timer;
    char pad30[10];
    Vec3 pos;
    int ax, angle, az;
    char pad64[238];
    short flags;
    char pad304[13851];
    signed char active;
    char pad14156[28];
    struct Object *target;
    char pad14188[196];
    short outflags;
} Object;
/* manual: typed fields and nested target tests preserve the original reloads and stack frame */
void actor_snap_to_target_anim_begin(Object *o)
{
    if (o->target) {
        if (item_check_player_interaction(o->target, 3, o)) {
            o->angle = vec_heading_toward(&o->pos, &o->target->pos);
            o->pos.x = o->target->pos.x;
            o->pos.z = o->target->pos.z;
        }
    }
    o->outflags = o->flags ^ 64;
    o->active = 1;
    actor_set_animation_pair(o, -1, 2, 30, -1, 2, 30);
    o->timer = 20;
}
#undef Model
#undef Actor
#undef Object
#undef ActorSlot

#define Model Model_s2
#define Actor Actor_s2
#define Object Object_s2
#define ActorSlot ActorSlot_s2
typedef ModelBlend Model;
typedef struct Actor {
    char tag;
    signed char player, kind;
    char pad3[19];
    signed char phase;
    char pad17[5];
    short timer;
    char pad1e[10];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[17];
    signed char hit;
    char pad132[0x168 - 0x132];
    float floor;
    char pad16c[0x446 - 0x16c];
    signed char turn_flag, move_flag;
    char pad448[0x374b - 0x448];
    signed char busy;
} Actor;
typedef struct ActorSlot {
    Actor *actor;
    char pad[0x3938 - 4];
} ActorSlot;
extern unsigned int game_frame_counter;
extern ActorSlot player_table_node18[];

void actor_turn_then_hop_brake(Actor *p)
{
    int step;
    p->busy = 1;
    if (p->timer) {
        step = (unsigned short)(actor_heading_to_goal_point(p) - p->heading) / p->timer;
        p->heading = (unsigned short)(p->heading + step);
        p->timer--;
    }
    if (anim_channels_update_playback(p)) {
        p->position.y += 50.0f;
        p->heading = actor_heading_to_goal_point(p);
        actor_push_along_heading(p, 30.0f, 30);
        p->acceleration.y = -1.5f;
        actor_set_animation_pair(p, p->player, 2, 7, p->player, 2, 7);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->turn_flag = 1;
        p->move_flag = 1;
        p->phase++;
    }
    actor_align_position_to_pole(p, 0.0f);
}

void actor_hop_brake_air_tick(Actor *p)
{
    Vec3 v;
    if (p->kind != 2 && (game_frame_counter & 3) == 0) {
        matrix_extract_origin_thunk(&player_table_node18[p->player].actor->position, &v);
        v.y = p->floor;
        smoke_puff_spawn_colored_single(p->player, &v);
    }
    if (p->timer) {
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
        p->timer--;
    }
    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 8, p->player, 2, 8);
        p->turn_flag = 1;
        p->move_flag = 1;
        p->phase++;
    }
}

void actor_hop_brake_finish(Actor *p)
{
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_hop_brake_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_turn_then_hop_brake(p);
        break;
    case 1:
        actor_hop_brake_air_tick(p);
        break;
    case 2:
        actor_hop_brake_finish(p);
        break;
    }
}
#undef Model
#undef Actor
#undef Object
#undef ActorSlot

#define Model Model_s3
#define Actor Actor_s3
#define Object Object_s3
#define ActorSlot ActorSlot_s3
typedef ModelBlend Model;
typedef struct Actor {
    char tag;
    signed char player, kind;
    char pad3[19];
    signed char phase, b23;
    char pad18[4];
    short timer, w30, w32, w34;
    char pad24[4];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[17];
    signed char hit;
} Actor;

void actor_knockback_bounce_begin(Actor *p)
{
    actor_set_animation_pair(p, p->player, 1, 11, p->player, 1, 11);
    p->velocity.x = math_cos_angle16(0x14000 - p->heading) * 15.0f;
    p->velocity.y = -10.0f;
    p->velocity.z = math_sin_angle16(0x14000 - p->heading) * 15.0f;
    p->acceleration.x = 0.0f;
    p->acceleration.y = 0.0f;
    p->acceleration.z = 0.0f;
    p->hit = 0;
    p->timer = 3;
}

void actor_knockback_bounce_tick(Actor *p)
{
    if (p->hit) {
        p->hit = 0;
        if (actor_find_tagged_opponent_b(p)) {
            if (--p->timer == 0) {
                actor_set_animation_pair(p, p->player, 1, 29, p->player, 1, 29);
                p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
                    p->models[1]->blenda0 = 1.0f;
                p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
                    p->models[1]->blend98 = 1.0f;
                p->velocity.x = -(math_cos_angle16(0x14000 - p->heading) * 7.5f);
                p->velocity.y = 15.0f;
                p->velocity.z = -(math_sin_angle16(0x14000 - p->heading) * 7.5f);
                p->acceleration.x = 0.0f;
                p->acceleration.y = -1.0f;
                p->acceleration.z = 0.0f;
                p->phase++;
                return;
            }
            if (p->timer != 1)
                actor_select_player_animation(p, 9);
            else
                actor_select_player_animation(p, 10);
        }
    }
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0))
        actor_set_action(p, 6, 0);
}

void actor_knockback_rebound_tick(Actor *p)
{
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0))
        actor_set_action(p, 6, 0);
}

void actor_knockback_bounce_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_knockback_bounce_tick(p);
        break;
    case 1:
        actor_knockback_rebound_tick(p);
        break;
    }
}
#undef Model
#undef Actor
#undef Object
#undef ActorSlot
typedef ModelBlend Model_s4;
typedef struct Actor_s4 {
    char pad0[0x118];
    Model_s4 *models[2];
    char pad120[0x3732 - 0x120];
    signed char move;
    signed char kind_3733;
} Actor_s4;
extern void actor_hop_kind_anim_start(Actor_s4 *);
extern void actor_hop_turn_begin(Actor_s4 *);
extern void actor_track_anim3_halt(Actor_s4 *);
extern void actor_track_lunge_start(Actor_s4 *);
extern void actor_track_anim15_start(Actor_s4 *);
extern void actor_kind_leap_anim_start(Actor_s4 *);
extern void actor_face_target_anim28_begin(Actor_s4 *);
extern void (*const actor_track_default_anim_handlers[])(Actor_s4 *);
/* Begin the animation of the current move kind; table callbacks for the rest, then unit blend weights. */
void actor_move_anim_begin_dispatch(Actor_s4 *p)
{
    switch (p->move) {
    case 0:
    case 1:
    case 10:
    case 11:
    default:
        actor_track_default_anim_handlers[p->kind_3733](p);
        break;
    case 2:
        actor_knockback_bounce_begin((void *)p);
        break;
    case 3:
        actor_hop_kind_anim_start(p);
        break;
    case 4:
        actor_hop_turn_begin(p);
        break;
    case 5:
        actor_track_anim3_halt(p);
        break;
    case 6:
        actor_track_lunge_start(p);
        break;
    case 7:
        actor_track_anim15_start(p);
        break;
    case 8:
        actor_crouch_launch_begin((void *)p);
        break;
    case 9:
        actor_kind_leap_anim_start(p);
        break;
    case 12:
        actor_crouch_launch_begin((void *)p);
        break;
    case 13:
        actor_snap_to_target_anim_begin((void *)p);
        break;
    case 14:
        actor_face_target_anim28_begin(p);
        break;
    }
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
}


extern void actor_hop_settle_tick(void *);
extern void actor_hop_state_tick(void *);
extern void actor_track_phase_dispatch(void *);
extern void actor_track_lunge_tick(void *);
extern void actor_air_combo_dispatch(void *);
extern int actor_snap_floor_height_ahead(void *);
extern void actor_integrate_fall_height(void *);
extern void actor_pitched_launch_dispatch(void *);

void actor_move_air_tick_dispatch(Actor_s4 *p)
{
    switch (p->move) {
    case 0:
    case 1:
    case 10:
    case 11:
    default:
        if (anim_channels_update_playback(p)) {
            actor_return_to_neutral(p);
            return;
        }
        anim_apply_root_motion_delta(p);
        goto integrate;
    case 2:
        actor_knockback_bounce_dispatch((void *)p);
        return;
    case 3:
        actor_hop_settle_tick(p);
        /* SHC keeps the switch-exit scratch selection for this adjacent label. */
        goto settle_done;
    settle_done:
        goto integrate;
    case 4:
        actor_hop_state_tick(p);
        break;
    case 5:
        actor_track_phase_dispatch(p);
        break;
    case 6:
        actor_track_lunge_tick(p);
        goto integrate;
    case 7:
        actor_reverse_launch_dispatch((void *)p);
        break;
    case 8:
        actor_crouch_hop_dispatch((void *)p);
        return;
    case 9:
        actor_air_combo_dispatch(p);
        return;
    case 12:
        actor_crouch_hop_dispatch((void *)p);
        return;
    case 13:
        actor_hop_brake_dispatch((void *)p);
    integrate:
        actor_snap_floor_height_ahead(p);
        actor_integrate_fall_height(p);
        if (actor_landing_check(p, 0, 0) == 2)
            actor_set_action(p, 6, 0);
        break;
    case 14:
        actor_pitched_launch_dispatch(p);
        return;
    }
}

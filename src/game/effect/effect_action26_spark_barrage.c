/* @unit 0c138c84-0c13a044 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ColorArgb Color;
typedef ModelBlend PlayerBody;
typedef struct {
    signed char active, index;
    char pad2[38];
    Vec3 position;
    Ang3 rotation;
    char pad40[0x118 - 0x40];
    PlayerBody *body;
    char pad11c[0x3715 - 0x11c];
    signed char action;
    char tail[0x3938 - 0x3716];
} Player;
typedef struct {
    char *model;
    char tail[0x3938 - 4];
} PlayerModel;

extern Player player_table[];
extern PlayerModel player_table_node4[];
extern int player_effect_model_banks[];
extern int effect_model_bank;
extern Vec3 effect_action26_zero_scale, effect_action26_unit_scale;

extern void object_destroy_and_unlink(void *);
extern void *object_create_with_initializer(int, int, int);
extern void player_voice_play(Player *, int);
extern int model_bank_bind_single_part(void *, int, int, int);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int rand(void);
extern void interp_vec3_linear(void *, void *, void *, int, int, int);
extern void actor_select_player_animation(void *, int);
extern void collision_body_config_set(void *, int, int, int, int, int, int, int);

#define Model Model_s1
#define Effect Effect_s1
typedef ModelPart Model;

typedef struct Effect Effect;
struct Effect {
    signed char active, player;
    char pad2[2];
    void (*update)(Effect *);
    char pad8[0x14 - 8];
    signed char phase;
    char pad15[7];
    short timer;
    char pad1e[0x40 - 0x1e];
    Vec3 scale;
    char pad4c[0xa4 - 0x4c];
    void *attachment;
    signed char visible, kind;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    Model *models[16];
};


extern Vec3 effect_action26_twin_wing_positions[];
extern int effect_action26_twin_wing_timings[];
extern int effect_action26_twin_wing_swing_angles[];
extern float effect_action26_twin_wing_swing_amplitudes[];

void effect_action26_twin_wing_tick(Effect *effect)
{
    if (player_table[effect->player].action != 26)
        effect->phase = 3;
    switch (effect->phase) {
    case 0: {
        player_voice_play(&player_table[effect->player], 36);
        ++effect->phase;
        model_bank_bind_single_part(effect->models[0], 0, 7,
                                    player_effect_model_banks[effect->player]);
        model_bank_bind_single_part(effect->models[1], 1, 7,
                                    player_effect_model_banks[effect->player]);
        effect->visible = 1;
        effect->flags = 31;
        effect->kind = 33;
        effect->scale = effect_action26_zero_scale;
        effect->models[0]->flags = 31;
        effect->models[0]->scale = effect_action26_zero_scale;
        effect->models[0]->position = effect_action26_twin_wing_positions[0];
        effect->models[1]->flags = 31;
        effect->models[1]->scale = effect_action26_zero_scale;
        effect->models[1]->position = effect_action26_twin_wing_positions[1];
        effect->models[0]->rotation.y =
            (int)(math_sin_angle16(effect_action26_twin_wing_swing_angles[0]) *
                      effect_action26_twin_wing_swing_amplitudes[0] * 65536.0f / 360.0f +
                  0.5f) &
            65535;
        effect->models[1]->rotation.y =
            (int)(math_sin_angle16(-effect_action26_twin_wing_swing_angles[0]) *
                      effect_action26_twin_wing_swing_amplitudes[0] * 65536.0f / 360.0f +
                  0.5f) &
            65535;
        effect->models[0]->rotation.x =
            (int)(math_sin_angle16(effect_action26_twin_wing_swing_angles[1]) *
                      effect_action26_twin_wing_swing_amplitudes[1] * 65536.0f / 360.0f +
                  0.5f) &
            65535;
        effect->models[1]->rotation.x =
            (int)(math_sin_angle16(-effect_action26_twin_wing_swing_angles[1]) *
                      effect_action26_twin_wing_swing_amplitudes[1] * 65536.0f / 360.0f +
                  0.5f) &
            65535;
    }
    case 1: {
        if (effect->timer >= effect_action26_twin_wing_timings[1] &&
            effect->timer <= effect_action26_twin_wing_timings[2]) {
            interp_vec3_linear(&effect->models[0]->scale, &effect_action26_unit_scale,
                               &effect_action26_zero_scale, effect->timer,
                               effect_action26_twin_wing_timings[2],
                               effect_action26_twin_wing_timings[1]);
            interp_vec3_linear(&effect->models[1]->scale, &effect_action26_unit_scale,
                               &effect_action26_zero_scale, effect->timer,
                               effect_action26_twin_wing_timings[2],
                               effect_action26_twin_wing_timings[1]);
        }
        if (effect->timer & 1)
            effect->scale = effect_action26_unit_scale;
        else
            effect->scale = effect_action26_zero_scale;
        if (effect->timer >= effect_action26_twin_wing_timings[5] &&
            effect->timer <= effect_action26_twin_wing_timings[0]) {
            interp_vec3_linear(&effect->models[0]->scale, &effect_action26_zero_scale,
                               &effect_action26_unit_scale, effect->timer,
                               effect_action26_twin_wing_timings[0],
                               effect_action26_twin_wing_timings[5]);
            interp_vec3_linear(&effect->models[1]->scale, &effect_action26_zero_scale,
                               &effect_action26_unit_scale, effect->timer,
                               effect_action26_twin_wing_timings[0],
                               effect_action26_twin_wing_timings[5]);
        }
        if (++effect->timer > effect_action26_twin_wing_timings[0])
            ++effect->phase;
        break;
    }
    default:
        player_voice_play(&player_table[effect->player], 37);
        object_destroy_and_unlink(effect);
    }
}

void effect_action26_twin_wing_spawn(signed char player)
{
    Effect *effect;
    if ((effect = object_create_with_initializer(5, 0, 2)) != 0) {
        effect->player = player;
        effect->update = effect_action26_twin_wing_tick;
        effect->attachment = player_table_node4[effect->player].model + 40;
    }
}
#undef Model
#undef Effect

#define Model Model_s2
#define Object Object_s2
typedef struct Model Model;
typedef struct Object {
    signed char active, id;
    char pad2[18];
    signed char phase;
    char pad15[7];
    short timer, spark;
    char pad20[8];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity;
    char pad58[0xa8 - 0x58];
    signed char visible;
    char pada9[3];
    short flags;
    char padae[22];
    Model *model;
} Object;
extern void vec3_rotate_by_euler_angles(Vec3 *, Ang3 *, Vec3 *);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void effect_spawn_tilted_burst(int, Vec3 *, Ang3 *, int);

void effect_thrown_spark_tick(Object *o)
{
    switch (o->phase) {
    case 0:
        o->phase++;
        o->visible = 1;
        o->flags = 15;
        o->scale = effect_action26_unit_scale;
        model_bank_bind_single_part(o->model, 0, 11, player_effect_model_banks[o->id]);
        o->velocity.z = 60.0f;
        vec3_rotate_by_euler_angles(&o->velocity, &o->rotation, &o->velocity);
        if (rand() % 16 == 0)
            player_voice_play(&player_table[o->id], 40);
        o->spark = rand() % 8;
        if (o->spark == 0) {
            o->spark = rand() % 5;
            o->spark = o->spark + 6;
        } else
            o->spark = -1;
    case 1:
        vector3_add_in_place(&o->position, &o->velocity);
        if (o->timer == o->spark)
            effect_spawn_tilted_burst(o->id, &o->position, &o->rotation, 2);
        if (++o->timer > 10)
            o->phase++;
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}
#undef Model
#undef Object

#define Obj Obj_s3
typedef Vec3 Vector;
typedef struct Obj Obj;
struct Obj {
    signed char active, id;
    char pad2[2];
    void (*callback)(Obj *);
    char pad8[32];
    Vector position;
    int pitch;
    int yaw;
};
extern int math_atan2_angle16(float, float);
extern float math_signed_sqrt(float);

void effect_spawn_aimed_thrown_spark(signed char owner, Vector *target, Vector *origin)
{
    Obj *o;
    Vector delta[1];
    int angle;
    float length;
    if ((o = object_create_with_initializer(1, 0, 1)) != 0) {
        o->id = owner;
        o->callback = (void (*)(Obj *))effect_thrown_spark_tick;
        o->position = *origin;
        delta->x = target->x - origin->x;
        delta->y = target->y - origin->y;
        delta->z = target->z - origin->z;
        if (delta->z == 0.0f)
            delta->z = 0.000001f;
        angle = math_atan2_angle16(delta->x, delta->z) & 65535;
        if ((angle - o->yaw) > 32768)
            angle -= 65536;
        if ((angle - o->yaw) < (-32768))
            angle += 65536;
        o->yaw += angle - o->yaw;
        o->yaw &= 65535;
        length = math_signed_sqrt((delta->x * delta->x) + (delta->z * delta->z));
        if (length == 0.0f)
            length = 0.000001f;
        angle = math_atan2_angle16(-delta->y, length) & 65535;
        if ((angle - o->pitch) > 32768)
            angle -= 65536;
        if ((angle - o->pitch) < (-32768))
            angle = angle + 65536;
        o->pitch += angle - o->pitch;
        o->pitch &= 65535;
        actor_select_player_animation(o, 50);
        collision_body_config_set(o, 3, 9, 0, 256, ~(1 << o->id), 0, 0);
    }
}
#undef Obj

#define Obj Obj_s4
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad22[6];
    short timer;
    char pad30[10];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad76[168 - 76];
    signed char visible;
    char pad169[3];
    short fade;
};
extern Vec3 effect_follow_player_scale[1];
extern Vec3 effect_follow_player_offset[1];
void effect_follow_player_with_offset(Obj *e)
{
    Player *player = &player_table[e->id];
    e->position = player->position;
    e->position.x += math_sin_angle16(player->rotation.y) * effect_follow_player_offset[0].x;
    e->position.y += effect_follow_player_offset[0].y;
    e->position.z += math_cos_angle16(player->rotation.y) * effect_follow_player_offset[0].z;
    e->rotation = player->rotation;
    if (player_table[e->id].action != 26)
        e->phase = 2;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->visible = 1;
        e->fade = 15;
        e->scale = effect_follow_player_scale[0];
    case 1:
        if (++e->timer > 160)
            e->phase++;
        break;
    case 2:
        object_destroy_and_unlink(e);
        break;
    }
}
#undef Obj

#define Obj Obj_s5
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)(Obj *);
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position, rotation, scale;
    char pad4c[32];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[22];
    Obj *models[16];
};

void effect_tick_model_cycle(Obj *e);
void effect_spawn_player_sound_mask(signed char player)
{
    Obj *e;
    if ((e = object_create_with_initializer(1, 0, 0)) != 0) {
        e->id = player;
        e->head.callback = (void (*)(Obj *))effect_follow_player_with_offset;
        actor_select_player_animation(e, 53);
        /* SHC's SHAD lowering preserves the original negative-player broadcast mask. */
        collision_body_config_set(e, 3, 9, 0, 256, ~(1 << e->id), 0, 0);
    }
}
void effect_tick_model_cycle(Obj *e)
{
    switch (e->phase) {
    case 0:
        ++e->phase;
    case 1:
        ++e->timer;
        ++e->frame;
        if (e->frame > 2)
            e->frame = 0;
        model_bank_bind_single_part(e->models[0], e->frame, 12, player_effect_model_banks[e->id]);
        e->enabled = 1;
        e->flags = 15;
        e->models[0]->active = 1;
        e->models[0]->head.model.flags = 15;
        e->models[0]->model_position.x = 0.0f;
        e->models[0]->model_position.y = 0.0f;
        e->models[0]->model_position.z = 30.0f;
        if (e->timer > 10)
            ++e->phase;
        break;
    default:
        object_destroy_and_unlink(e);
    }
}
void effect_spawn_attached_model_cycle(signed char player, void *attachment)
{
    Obj *e;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        e->id = player;
        e->head.callback = effect_tick_model_cycle;
        e->attachment = attachment;
    }
}
#undef Obj

#define Model Model_s6
#define Obj Obj_s6
typedef ModelPart Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)(Obj *);
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, origin;
    char pad100[8];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha, red, green, blue;
    int model_count;
    Model *models[16];
    char pad260[792];
    struct {
        Vec3 target;
        float distance;
    } state;
};

void effect_tick_random_sprite_cycle(Obj *e)
{
    int polar[2];
    Vec3 saved;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 15;
        e->kind = 33;
        polar[0] = rand() % 4;
        polar[1] = rand() % 16;
        e->position.x += 30.0f * ((float)polar[0] * math_cos_angle16(polar[1] << 12));
        e->position.y += 30.0f * ((float)polar[0] * math_sin_angle16(polar[1] << 12));
        e->position.y += 80.0f;
        e->frame = rand() % 4;
    case 1:
        if (e->timer & 1) {
            e->frame++;
            e->frame &= 3;
        }
        saved = e->models[0]->position;
        model_bank_bind_single_part(e->models[0], e->frame, 23, effect_model_bank);
        e->models[0]->flags = 47;
        e->models[0]->position = saved;
        if (++e->timer >= 8)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
void effect_spawn_random_sprite_cycle(signed char player, Vec3 *position)
{
    Obj *e;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        e->id = player;
        e->head.callback = effect_tick_random_sprite_cycle;
        e->position = *position;
    }
}
#undef Model
#undef Obj

#define Model Model_s7
#define Obj Obj_s7
typedef struct Model {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[12];
    Color color;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad4c[0x6c - 0x4c];
    Vec3 model_position;
    Ang3 model_rotation;
    Vec3 model_scale;
} Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id;
    char pad2[2];
    void (*callback)(Obj *);
    char pad8[12];
    signed char phase, step;
    char pad16[6];
    short timer, frame, count;
    char pad22[6];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char visible, kind;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    Model *models[16];
};

extern Vec3 effect_action26_barrage_emitter_scales[];
extern int effect_action26_barrage_emitter_timings[];
extern union {
    int s;
    unsigned int u;
} effect_action26_barrage_emitter_spread[];
extern Color effect_action26_barrage_emitter_colors[];
extern Color effect_action26_barrage_clear_color;
extern int effect_barrage_fan_yaws[];
extern float effect_barrage_fan_radii[];
extern float effect_barrage_fan_heights[];
extern int effect_barrage_fan_frames[];
extern int effect_barrage_fan_pitches[];
extern int effect_action26_barrage_frame_ranges[];
extern int effect_action26_barrage_controller_timings[];
extern Color effect_action26_barrage_controller_colors[];
extern void vec3_transform_point_by_matrix(Vec3 *, Vec3 *, void *);

void effect_action26_barrage_emitter_tick(Obj *e)
{
    Vec3 target, origin;
    int polar[2];
    e->rotation = player_table[e->id].rotation;
    e->rotation.x += e->models[3]->model_rotation.x;
    e->rotation.y += e->models[3]->model_rotation.y;
    e->rotation.z += e->models[3]->model_rotation.z;
    e->position = player_table[e->id].position;
    e->position.x += math_sin_angle16(e->rotation.y) * e->models[3]->model_position.x;
    e->position.y += e->models[3]->model_position.y;
    e->position.z += math_cos_angle16(e->rotation.y) * e->models[3]->model_position.z;
    if (player_table[e->id].action != 26) {
        if (e->phase < 3)
            e->phase = 3;
    }
    switch (e->phase) {
    case 0:
        e->phase++;
        e->visible = 1;
        e->flags = 31;
        e->kind = 33;
        model_bank_bind_single_part(e->models[0], 0, 6, player_effect_model_banks[e->id]);
        model_bank_bind_single_part(e->models[1], 1, 6, player_effect_model_banks[e->id]);
    case 1:
        if (e->timer <= effect_action26_barrage_emitter_timings[1])
            interp_vec3_linear(&e->scale, &effect_action26_barrage_emitter_scales[1],
                               &effect_action26_barrage_emitter_scales[0], e->timer,
                               effect_action26_barrage_emitter_timings[1], 0);
        if (e->timer >= effect_action26_barrage_emitter_timings[1] &&
            e->timer <= effect_action26_barrage_emitter_timings[2])
            interp_vec3_linear(&e->scale, &effect_action26_barrage_emitter_scales[2],
                               &effect_action26_barrage_emitter_scales[1], e->timer,
                               effect_action26_barrage_emitter_timings[2],
                               effect_action26_barrage_emitter_timings[1]);
        if (++e->timer == effect_action26_barrage_emitter_timings[2]) {
            e->phase++;
            e->count = rand() % 64;
            e->models[1]->model_rotation.x =
                e->models[2]->model_rotation.x +
                ((int)((rand() % effect_action26_barrage_emitter_spread[2].s -
                        (int)effect_action26_barrage_emitter_spread[2].u / 2) *
                           effect_action26_barrage_emitter_spread[0].s * 65536.0f / 360.0f +
                       0.5f) &
                 65535);
            e->models[1]->model_rotation.y =
                e->models[2]->model_rotation.y +
                ((int)((rand() % effect_action26_barrage_emitter_spread[3].s -
                        (int)effect_action26_barrage_emitter_spread[3].u / 2) *
                           effect_action26_barrage_emitter_spread[1].s * 65536.0f / 360.0f +
                       0.5f) &
                 65535);
        }
        break;
    case 2:
        if (e->timer >= e->frame) {
            polar[0] = rand() % 4;
            polar[1] = rand() % 16;
            e->position.x += 3.0f * ((float)polar[0] * math_cos_angle16(polar[1] << 12));
            e->position.y += 3.0f * ((float)polar[0] * math_sin_angle16(polar[1] << 12));
            if (++e->count % 4 == 0) {
                origin = effect_action26_zero_scale;
                e->models[1]->model_rotation.x =
                    e->models[2]->model_rotation.x +
                    ((int)((rand() % effect_action26_barrage_emitter_spread[2].s -
                            (int)effect_action26_barrage_emitter_spread[2].u / 2) *
                               effect_action26_barrage_emitter_spread[0].s * 65536.0f / 360.0f +
                           0.5f) &
                     65535);
                e->models[1]->model_rotation.y =
                    e->models[2]->model_rotation.y +
                    ((int)((rand() % effect_action26_barrage_emitter_spread[3].s -
                            (int)effect_action26_barrage_emitter_spread[3].u / 2) *
                               effect_action26_barrage_emitter_spread[1].s * 65536.0f / 360.0f +
                           0.5f) &
                     65535);
                vec3_transform_point_by_matrix(&origin, &origin, &e->models[1]->position);
                target = effect_action26_zero_scale;
                target.z = 1.0f;
                vec3_transform_point_by_matrix(&target, &target, &e->models[1]->position);
                effect_spawn_aimed_thrown_spark(e->id, &target, &origin);
            }
            if (e->count % 65 == 0)
                effect_spawn_attached_model_cycle(e->id, &e->models[1]->position);
        }
        if (++e->timer > effect_action26_barrage_emitter_timings[0] + e->frame) {
            e->phase++;
            e->timer = 0;
        }
        break;
    case 3:
        if (++e->timer > 10) {
            e->phase++;
            e->timer = 0;
        }
        break;
    case 4:
        e->step++;
        e->models[1]->active = 0;
        model_bank_bind_single_part(e->models[0], 2, 6, player_effect_model_banks[e->id]);
        e->models[0]->flags = 527;
    case 5:
        if (e->timer & 1) {
            e->models[0]->color = effect_action26_barrage_emitter_colors[e->count & 1];
            e->count++;
        }
        if (e->timer >= effect_action26_barrage_emitter_timings[3] &&
            e->timer <= effect_action26_barrage_emitter_timings[4])
            interp_vec3_linear(&e->scale, &effect_action26_barrage_emitter_scales[4],
                               &effect_action26_barrage_emitter_scales[3], e->timer,
                               effect_action26_barrage_emitter_timings[4], 0);
        if (e->timer % 5 == 0)
            effect_spawn_random_sprite_cycle(e->id, &e->position);
        if (++e->timer > effect_action26_barrage_emitter_timings[4])
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
    }
}

void effect_action26_barrage_emitter_spawn(signed char player, Vec3 *position, Ang3 *rotation,
                                           int frame, int spin)
{
    Obj *e;
    if ((e = object_create_with_initializer(5, 0, 4)) != 0) {
        e->id = player;
        e->callback = effect_action26_barrage_emitter_tick;
        e->frame = frame;
        e->models[1]->model_rotation.x = spin;
        e->models[2]->model_rotation.x = spin;
        e->models[3]->model_position = *position;
        e->models[3]->model_rotation = *rotation;
    }
}

void effect_action26_barrage_controller_tick(Obj *e)
{
    Ang3 rotation;
    Vec3 position;
    int i;
    Player *player = &player_table[e->id];
    if (player->action != 26)
        e->phase = 3;
    {
        Player *players = player_table;
        e->position = players[e->id].position;
        e->rotation = players[e->id].rotation;
    }
    switch (e->phase) {
    case 0:
        if (player->body->frame >= 20.0f) {
            e->phase++;
            effect_action26_twin_wing_spawn(player->index);
        }
        break;
    case 1:
        if (++e->timer > 20) {
            e->phase++;
            e->timer = 0;
            model_bank_bind_single_part(e->models[0], 0, 16, player_effect_model_banks[e->id]);
            e->visible = 1;
            e->flags = 15;
            e->kind = 33;
            e->models[0]->flags = 543;
            e->models[0]->color = effect_action26_barrage_clear_color;
        }
        break;
    case 2:
        if (e->frame < 2) {
            if (e->timer % 3 == 0) {
                for (i = effect_action26_barrage_frame_ranges[e->frame * 2];
                     i <= (effect_action26_barrage_frame_ranges + e->frame * 2)[1]; i = i + 1) {
                    rotation.x = 0;
                    rotation.y = effect_barrage_fan_yaws[i];
                    rotation.z = 0;
                    position.x = effect_barrage_fan_radii[i];
                    position.y = effect_barrage_fan_heights[i];
                    position.z = effect_barrage_fan_radii[i];
                    {
                        int fr = effect_barrage_fan_frames[i];
                        effect_action26_barrage_emitter_spawn(player->index, &position, &rotation,
                                                              fr, effect_barrage_fan_pitches[i]);
                    }
                }
                e->frame++;
            }
        }
        if (e->timer == 0)
            effect_spawn_player_sound_mask(e->id);
        if (e->timer & 1) {
            e->models[0]->color = effect_action26_barrage_controller_colors[e->count & 1];
            e->count++;
        }
        if (e->timer >= effect_action26_barrage_controller_timings[1] &&
            e->timer <= effect_action26_barrage_controller_timings[2])
            interp_vec3_linear(&e->models[0]->model_scale, &effect_action26_unit_scale,
                               &effect_action26_zero_scale, e->timer,
                               effect_action26_barrage_controller_timings[2],
                               effect_action26_barrage_controller_timings[1]);
        if (e->timer >= effect_action26_barrage_controller_timings[3] &&
            e->timer <= effect_action26_barrage_controller_timings[4])
            interp_vec3_linear(&e->models[0]->model_scale, &effect_action26_zero_scale,
                               &effect_action26_unit_scale, e->timer,
                               effect_action26_barrage_controller_timings[4],
                               effect_action26_barrage_controller_timings[3]);
        if (++e->timer > effect_action26_barrage_controller_timings[0])
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
    }
}
#undef Model
#undef Obj

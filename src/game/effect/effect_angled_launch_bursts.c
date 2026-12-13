/* @unit 0c13d04c-0c13e124 @fill 00 -extra=a=400 */
#include "ps2_render.h"
typedef struct CanonEffect {
    unsigned char _l3p0[0x10];
    unsigned char *owner; /* +0x10 */
    signed char phase; /* +0x14 */
    signed char subphase; /* +0x15 */
    unsigned char _l3p1[0x6];
    short timer; /* +0x1C */
    short frame; /* +0x1E */
    unsigned char _l3p2[8];
    Vec3 position; /* +0x28 */
    unsigned char _angles_and_scale[24];
    Vec3 velocity; /* +0x4C */
    Vec3 acceleration; /* +0x58 */
    unsigned char _l3p3[0x60];
    unsigned char *models[16]; /* +0xC4 */
    unsigned char _l3p4[0x2D];
    signed char hit_131; /* +0x131 */
} CanonEffect;
typedef ModelPart CanonModel;
#include "ps2_effect.h"
typedef unsigned char u8;
typedef struct {
    int words[3];
} Words3;
typedef struct {
    int words[4];
} Words4;
typedef ModelPart PlayerModel;
typedef struct {
    PlayerModel *model;
    char pad4[0x3938 - 4];
} PlayerModelSlot;
typedef ModelPart Part;
typedef struct Effect Effect;
struct Effect {
    signed char active, id, variant;
    char pad3;
    void (*tick)();
    char pad8[8];
    Effect *owner;
    signed char phase, subphase, grow_phase;
    char pad23[5];
    short timer, tail_timer;
    char pad32[8];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale, velocity, acceleration;
    char pad100[68];
    signed char visible, layer;
    char pad170[2];
    short flags;
    char pad174[6];
    Vec3 color;
    char pad192[4];
    Part *parts[3];
    char pad208[302 - 208];
    short spin_timer;
    char pad304[0x41c - 304];
    int argument;
};
typedef Vec3 F2_Vec3;
typedef Ang3 F2_Ang3;
typedef struct {
    int pitch, yaw, extra;
} AngleEntry;
typedef struct F2_Part {
    signed char flag;
    char pad1[5];
    short w6;
} F2_Part;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)();
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad22[6];
    short timer;
    char pad30[10];
    F2_Vec3 position;
    F2_Ang3 rotation;
    F2_Vec3 scale;
    F2_Vec3 velocity;
    char pad88[80];
    signed char s168, s169;
    char pad170[2];
    short w172;
    char pad174[6];
    F2_Vec3 color;
    char pad192[4];
    F2_Part *parts[214];
    struct Work {
        int angle;
    } work;
};
typedef struct Model {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[12];
    float alpha, red, green, blue;
    char pad24[72];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity;
    Ang3 pull;
} Model;
typedef struct F3_Obj F3_Obj;
struct F3_Obj {
    signed char active, player, variant;
    char pad3;
    void (*callback)();
    char pad8[8];
    F3_Obj *owner;
    signed char phase;
    char pad15[7];
    short timer;
    char pad1e[10];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[0xc0 - 0xae];
    int model_count;
    Model *models[16];
};
typedef struct {
    F3_Obj *hand;
    char pad4[0x3938 - 4];
} PlayerHand;
typedef Vec3 F4_Vec3;
typedef Ang3 F4_Ang3;
typedef ModelPart F4_Model;
typedef struct F4_Obj F4_Obj;
struct F4_Obj {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)();
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    F4_Obj *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    F4_Vec3 position;
    F4_Ang3 rotation;
    F4_Vec3 scale;
    F4_Vec3 velocity, origin;
    char pad100[8];
    F4_Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha, red, green, blue;
    int model_count;
    union {
        F4_Model *models[16];
        unsigned char bytes[64];
    } parts;
    char pad260[792];
    struct {
        F4_Vec3 target;
        float distance;
    } state;
};
typedef Vec3 F5_Vec3;
typedef Ang3 Angles;
typedef struct {
    signed char frames[16];
} Work;
typedef struct F5_Obj F5_Obj;
struct F5_Obj {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)();
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    F5_Obj *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    F5_Vec3 position;
    Angles rotation;
    F5_Vec3 scale;
    char pad4c[32];
    F5_Vec3 model_position;
    Angles model_rotation;
    F5_Vec3 model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[18];
    int model_count;
    F5_Obj *models[16];
    char pad104[792];
    Work work;
};
extern int model_bank_get_part_count();
extern int model_bank_bind_object_parts();
extern int model_bank_bind_part_origin();
extern void collision_body_config_set(void *, signed char, signed char, signed char, short, short,
                                      short, short);
extern int effect_spawn_owner_ring_debris();
extern void vector3_add_in_place(void *, const void *);
extern int actor_select_player_animation();
extern int collision_region_list_has_entries();
extern float math_cos_angle16();
extern float math_sin_angle16();
extern int matrix_extract_origin_thunk();
extern int matrix_load_extension_identity();
extern int matrix_rotate_x_axis();
extern int matrix_rotate_xz_by_angle();
extern int matrix_transform_point_xyz();
extern void *object_create_with_initializer();
extern int object_destroy_and_unlink();
extern void player_voice_play_at(void *, int, const void *);
extern int rand();
void effect_angled_launch_part_tick(CanonEffect *);
void effect_spawn_angled_launch_part();
void effect_tick_spin_land_fade();
void effect_angled_part_burst_spawn();
void effect_scale_in_fade_tick();
void effect_spawn_hand_burst();
void effect_tick_hand_burst();
void hand_burst_fan_spawn();
void hand_burst_fan_tick();
void dual_model_ring_spawn();
void dual_model_ring_animate_frames();
void effect_nine_part_ring_motion();
void effect_spawn_nine_part_ring();
void effect_tick_four_frame_ring();
void effect_tick_owner_ring();
extern const AngleEntry effect_angled_part_burst_angles[];
extern const F2_Vec3 effect_angled_part_burst_point;
extern F4_Vec3 hand_burst_fan_offsets[];
extern int effect_model_bank;
extern int player_effect_model_banks[];
extern PlayerModelSlot player_table_node4[];
extern PlayerHand game_player_objects_0c53256c[];
#undef V3
#define V3(p, n) (*(Words3 *)((u8 *)(p) + (n)))
#undef V4
#define V4(p, n) (*(Words4 *)((u8 *)(p) + (n)))
#undef B
#define B(p, n) (*(signed char *)((u8 *)(p) + (n)))
#undef W
#define W(p, n) (*(short *)((u8 *)(p) + (n)))
#undef L
#define L(p, n) (*(int *)((u8 *)(p) + (n)))
#undef F
#define F(p, n) (*(float *)((u8 *)(p) + (n)))
#undef P
#define P(p, n) (*(u8 **)((u8 *)(p) + (n)))
void effect_angled_launch_part_tick(CanonEffect *e)
{
    u8 *owner = e->owner;
    int i;
    switch (e->phase) {
    case 0:
        ++e->phase;
        e->timer = 600;
        e->frame = 5;
        effect_spawn_owner_ring_debris(e);
        /* fall through */
    case 1:
        vector3_add_in_place(&e->position, &e->velocity);
        vector3_add_in_place(&e->velocity, &e->acceleration);
        (((CanonModel *)e->models[0])->rotation.x) += 1820;
        switch (e->subphase) {
        case 0:
            if (e->hit_131 || collision_region_list_has_entries(e) || !(e->velocity.y > 0.0f)) {
                ++e->subphase;
                dual_model_ring_spawn(e);
                effect_spawn_nine_part_ring(e);
            }
            break;
        case 1:
            for (i = 0; i < 7; ++i)
                effect_angled_part_burst_spawn(e, 0, i);
            player_voice_play_at(owner, 37, &e->position);
            hand_burst_fan_spawn(e);
            ++e->phase;
            break;
        }
        if (--e->timer <= 0)
            ++e->phase;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
#undef V3
#undef V4
#undef B
#undef W
#undef L
#undef F
#undef P
void effect_spawn_angled_launch_part(owner, variant, arg) Effect *owner;
unsigned char variant;
int arg;
{
    Effect *effect;
    if ((effect = object_create_with_initializer(
             1, 0, model_bank_get_part_count(8, player_effect_model_banks[owner->id]))) == 0)
        return;
    effect->id = owner->id;
    effect->position = owner->position;
    effect->rotation = owner->rotation;
    effect->variant = variant;
    effect->tick = (void (*)())effect_angled_launch_part_tick;
    effect->rotation.x = 5461;
    effect->scale.x = effect->scale.y = effect->scale.z = 1.0f;
    effect->visible = 1;
    effect->flags = 15;
    effect->layer = 33;
    model_bank_bind_part_origin(effect->parts[0], 0, 8, player_effect_model_banks[effect->id]);
    effect->parts[0]->active = 1;
    effect->parts[0]->flags = 15;
    effect->owner = owner;
    if (effect->variant) {
        int *argument = &effect->argument;
        *argument = arg;
    }
    collision_body_config_set(effect, 1, 48, 2, 256, ~(1 << effect->id), 0, 240);
    actor_select_player_animation(effect, 96);
    matrix_extract_origin_thunk(player_table_node4[effect->id].model->transform, &effect->position);
    effect->velocity.y = 25.0f;
    effect->acceleration.y = -1.0f;
    effect->velocity.x = math_sin_angle16(effect->rotation.y) * 20.0f;
    effect->velocity.z = math_cos_angle16(effect->rotation.y) * 20.0f;
}
void effect_tick_spin_land_fade(effect) Effect *effect;
{
    switch (effect->phase) {
    case 0:
        ++effect->phase;
        effect->timer = 600;
        /* fall through */
    case 1:
        if (--effect->timer <= 0)
            effect->phase = 99;
        switch (effect->subphase) {
        case 0:
            vector3_add_in_place(&effect->position, &effect->velocity);
            vector3_add_in_place(&effect->velocity, &effect->acceleration);
            effect->parts[0]->rotation.z += 1820;
            effect->parts[1]->rotation.z -= 1820;
            if (collision_region_list_has_entries(effect)) {
                ++effect->subphase;
                effect->parts[0]->active = 0;
                effect->parts[1]->active = 0;
                effect->parts[2]->active = 1;
                effect->parts[2]->flags |= 16;
                effect->parts[2]->scale.x = effect->parts[2]->scale.y = effect->parts[2]->scale.z =
                    1.0f;
                effect->parts[2]->rotation.y = 0x8000;
                effect->tail_timer = 30;
                effect->velocity.x = effect->velocity.y = effect->velocity.z = 0.0f;
                effect->spin_timer = 0;
                effect->rotation.x = effect->rotation.z = 0;
            }
            break;
        case 1:
            switch (effect->grow_phase) {
            case 0:
                effect->parts[2]->scale.y += 0.2f;
                if (!(effect->parts[2]->scale.y < 2.0f)) {
                    effect->parts[2]->scale.y = 2.0f;
                    ++effect->grow_phase;
                    effect->flags |= 0x200;
                    effect->color.x = effect->color.y = effect->color.z = 1.0f;
                }
                break;
            default: {
                Part *part;
                effect->parts[2]->scale.z += 0.1f;
                part = effect->parts[2];
                part->scale.x = part->scale.z;
                effect->parts[2]->scale.y -= 0.2f;
                if (effect->parts[2]->scale.y < 0.0f) {
                    effect->parts[2]->scale.y = 0.0f;
                    ++effect->phase;
                }
                effect->color.z -= 0.1f;
                if (!(effect->color.z > 0.0f))
                    effect->color.z = 0.0f;
                effect->color.x = effect->color.y = effect->color.z;
                break;
            }
            }
            break;
        }
        break;
    default:
        object_destroy_and_unlink(effect);
    }
}
void effect_angled_part_burst_spawn(owner, variant, angle) Obj *owner;
signed char variant;
int angle;
{
    F2_Vec3 v;
    Obj *obj;
    struct Work *w;
    int i, n;
    n = model_bank_get_part_count(10, player_effect_model_banks[owner->id]);
    if ((obj = object_create_with_initializer(1, 0, n)) == 0)
        return;
    for (i = 0; i < n; i++) {
        model_bank_bind_part_origin(obj->parts[i], i, 10, player_effect_model_banks[owner->id]);
        obj->parts[i]->flag = 1;
        obj->parts[i]->w6 = 15;
    }
    obj->id = owner->id;
    obj->variant = variant;
    obj->callback = effect_tick_spin_land_fade;
    obj->owner = owner;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->s168 = 1;
    obj->w172 = 31;
    obj->s169 = 33;
    collision_body_config_set(obj, 1, 49, 0, 256, ~(1 << obj->id), 0, 240);
    actor_select_player_animation(obj, 97);
    w = &obj->work;
    w->angle = angle;
    if (obj->variant == 0)
        obj->position = owner->position;
    else
        matrix_extract_origin_thunk(player_table_node4[obj->id].model->transform, &obj->position);
    obj->rotation.x = obj->variant ? 8192 : 14563;
    obj->rotation.y = owner->rotation.y;
    matrix_load_extension_identity();
    matrix_rotate_xz_by_angle(effect_angled_part_burst_angles[w->angle].yaw);
    matrix_rotate_x_axis(effect_angled_part_burst_angles[w->angle].pitch);
    matrix_transform_point_xyz(&effect_angled_part_burst_point, &v);
    matrix_load_extension_identity();
    matrix_rotate_xz_by_angle(obj->rotation.y);
    matrix_rotate_x_axis(obj->rotation.x);
    matrix_transform_point_xyz(&v, &obj->velocity);
    obj->parts[2]->flag = 0;
}
void effect_scale_in_fade_tick(e) Obj *e;
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
        e->timer = 60;
    case 1:
        switch (e->subphase) {
        case 0:
            e->scale.z += 0.1f;
            e->scale.x = e->scale.y = e->scale.z;
            if (!(e->scale.z < 1.0f)) {
                e->subphase++;
                e->w172 |= 0x200;
                e->color.x = e->color.y = e->color.z = 1.0f;
            }
            break;
        case 1:
            if (e->color.z > 0.0f) {
                e->color.z -= 0.1f;
                e->color.x = e->color.y = e->color.z;
            }
            break;
        }
        if (--e->timer <= 0)
            e->phase = 99;
        break;
    default:
        object_destroy_and_unlink(e);
    }
}
void effect_spawn_hand_burst(owner, variant) F3_Obj *owner;
unsigned char variant;
{
    Vec3 v;
    F3_Obj *o;
    if (!(o = object_create_with_initializer(
              5, 0, model_bank_get_part_count(9, player_effect_model_banks[owner->player]))))
        return;
    model_bank_bind_object_parts(o, 9, player_effect_model_banks[owner->player]);
    o->player = owner->player;
    o->position = owner->position;
    matrix_extract_origin_thunk(&game_player_objects_0c53256c[o->player].hand->position,
                                &o->position);
    {
        F3_Obj *actor = owner;
        o->variant = variant;
        o->callback = effect_scale_in_fade_tick;
        o->owner = actor;
        o->rotation.y = actor->rotation.y;
    }
    o->rotation.x = !variant ? -5461 : 5461;
    matrix_load_extension_identity();
    matrix_rotate_xz_by_angle(o->rotation.y);
    matrix_rotate_x_axis(o->rotation.x);
    v.y = 0.0f;
    v.x = 0.0f;
    v.z = 50.0f;
    matrix_transform_point_xyz(&v, &v);
    vector3_add_in_place(&o->position, &v);
    o->scale.z = 0.0f;
    o->scale.y = 0.0f;
    o->scale.x = 0.0f;
    o->enabled = 1;
    o->flags = 31;
    o->kind = 33;
}
void effect_tick_hand_burst(o) F3_Obj *o;
{
    Vec3 v;
    Model *part;
    int i, a;
    unsigned int offset;
    switch (o->phase) {
    case 0:
        ++o->phase;
        o->timer = 60;
        for (offset = 0;;) {
            part = *(Model **)((char *)&o->models[0] + offset);
            part->velocity.z = 0.0f;
            part->velocity.x = 0.0f;
            part->velocity.y = 10.0f;
            part->pull.y = -1;
            offset += sizeof(Model *);
            if (offset >= 2 * sizeof(Model *))
                break;
        }
        for (i = 2; i < o->model_count; i++) {
            part = o->models[i];
            a = (i - 2) * 10922;
            part->velocity.x = math_sin_angle16(a) * 5.0f;
            part->velocity.z = math_cos_angle16(a) * 5.0f;
            part->velocity.y = 10.0f;
            part->pull.y = -1;
        }
        /* fall through */
    case 1:
        for (i = 0; i < o->model_count; i++) {
            part = o->models[i];
            vector3_add_in_place(&part->position, &part->velocity);
            v.x = (float)part->pull.x;
            v.y = (float)part->pull.y;
            v.z = (float)part->pull.z;
            vector3_add_in_place(&part->velocity, &v);
            part->rotation.y += 1820;
        }
        if (o->timer <= 10)
            o->enabled ^= 1;
        if (--o->timer <= 0)
            o->phase = 99;
        break;
    default:
        object_destroy_and_unlink(o);
    }
}
void hand_burst_fan_spawn(owner) F4_Obj *owner;
{
    F4_Obj *e;
    int total = 8;
    int i;
    if ((e = object_create_with_initializer(5, 1, total)) == 0)
        return;
    e->id = owner->id;
    e->position = owner->position;
    e->variant = owner->variant;
    e->head.callback = (void *)(effect_tick_hand_burst);
    e->owner = owner;
    e->scale = owner->scale;
    e->enabled = 1;
    e->flags = 15;
    e->kind = 33;
    for (i = 0; i < 2; i++) {
        model_bank_bind_part_origin(e->parts.models[i], 1, 8, player_effect_model_banks[e->id]);
        e->parts.models[i]->active = 1;
        e->parts.models[i]->flags = 15;
        e->parts.models[i]->rotation.z = i * 0x8000;
        vector3_add_in_place(&e->parts.models[i]->position, &hand_burst_fan_offsets[i]);
    }
    for (i = 2; i < 5; i++) {
        model_bank_bind_part_origin(e->parts.models[i], 2, 8, player_effect_model_banks[e->id]);
        e->parts.models[i]->active = 1;
        e->parts.models[i]->flags = 15;
        e->parts.models[i]->rotation.z = i * 1820;
        vector3_add_in_place(&e->parts.models[i]->position, &hand_burst_fan_offsets[i]);
    }
    for (i = 5; i < total; i++) {
        model_bank_bind_part_origin(e->parts.models[i], 3, 8, player_effect_model_banks[e->id]);
        e->parts.models[i]->active = 1;
        e->parts.models[i]->flags = 15;
        e->parts.models[i]->rotation.z = i * 1820;
        vector3_add_in_place(&e->parts.models[i]->position, &hand_burst_fan_offsets[i]);
    }
}
void hand_burst_fan_tick(e) F4_Obj *e;
{
    unsigned int i;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
        e->timer = 10;
    case 1:
        for (i = 0; i < 2; i++) {
            e->parts.models[i]->rotation.x += 3640;
        }
        if ((--e->timer) <= 0)
            e->phase = 99;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
#undef B
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#undef W
#define W(p, o) (*(short *)((char *)(p) + (o)))
#undef H
#define H(p, o) W(p, o)
#undef L
#define L(p, o) (*(int *)((char *)(p) + (o)))
#undef F
#define F(p, o) (*(float *)((char *)(p) + (o)))
#undef PARTS
#define PARTS(p) ((char **)((char *)(p) + 196))
#undef COPY3
#define COPY3(d, s) (*(F5_Vec3 *)(d) = *(F5_Vec3 *)(s))
void dual_model_ring_spawn(owner) F5_Obj *owner;
{
    F5_Obj *e;
    unsigned i;
    if ((e = object_create_with_initializer(5, 0, 2)) != 0) {
        e->id = owner->id;
        e->position = owner->position;
        e->variant = owner->variant;
        e->head.callback = (void *)(hand_burst_fan_tick);
        e->owner = owner;
        e->scale.x = e->scale.y = e->scale.z = 0.2f;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        e->rotation.x = 0x4000;
        e->rotation.y = owner->rotation.x;
        e->rotation.z = 0x4000;
        for (i = 0; i < 2; i++) {
            model_bank_bind_part_origin(e->models[i], 0, 5, effect_model_bank);
            e->models[i]->active = 1;
            e->models[i]->head.model.flags = 15;
            e->models[i]->model_rotation.x = i * 0x8000;
        }
    }
}
void dual_model_ring_animate_frames(e) F5_Obj *e;
{
    Work *w = &e->work;
    int i;
    if (--e->delay <= 0) {
        e->delay = 5;
        for (i = 0; i < e->model_count; i++) {
            if (++w->frames[i] > 7)
                w->frames[i] = 0;
            model_bank_bind_part_origin(e->models[i], w->frames[i], 9, effect_model_bank);
        }
    }
}
void effect_nine_part_ring_motion(effect) F5_Obj *effect;
{
    struct PartMotion {
        char pad[108];
        F5_Vec3 position;
        char gap[24];
        F5_Vec3 velocity;
        Angles acceleration;
    };
    F5_Vec3 v;
    struct PartMotion *part;
    int i, a, speed;
    switch (effect->phase) {
    case 0:
        ++effect->phase;
        effect->timer = 60;
        effect->delay = 5;
        for (i = 0; i < effect->model_count; i++) {
            float rate;
            part = (struct PartMotion *)effect->models[i];
            speed = rand() % 5 + 5;
            part->velocity.x = math_sin_angle16((a = i * 7281)) * (rate = (float)speed);
            part->velocity.z = math_cos_angle16(a) * rate;
            {
                int height = rand() % 11 - 5;
                part->velocity.y = (float)height;
            }
        }
    case 1:
        for (i = 0; i < effect->model_count; i++) {
            part = (struct PartMotion *)effect->models[i];
            vector3_add_in_place(&part->position, &part->velocity);
            v.x = (float)part->acceleration.x;
            v.y = (float)part->acceleration.y;
            v.z = (float)part->acceleration.z;
            vector3_add_in_place(&part->velocity, &v);
        }
        if (effect->timer <= 10)
            effect->enabled ^= 1;
        if (--effect->timer <= 0)
            effect->phase = 99;
        dual_model_ring_animate_frames(effect);
        break;
    default:
        object_destroy_and_unlink(effect);
    }
}
void effect_spawn_nine_part_ring(p) int p;
{
    F5_Obj *e;
    int i;
    const int part_count = 9;
    unsigned char enabled;
    if ((e = object_create_with_initializer(5, 1, part_count)) != 0) {
        *((signed char *)(((char *)e) + 1)) = *((signed char *)(((char *)p) + 1));
        *((F5_Vec3 *)((int)e + 40)) = *((F5_Vec3 *)(p + 40));
        *((F5_Vec3 *)((int)e + 52)) = *((F5_Vec3 *)(p + 52));
        *((signed char *)(((char *)e) + 2)) = *((signed char *)(((char *)p) + 2));
        *((int *)(((char *)e) + 4)) = (int)effect_nine_part_ring_motion;
        *((int *)(((char *)e) + 16)) = p;
        *((F5_Vec3 *)((int)e + 64)) = *((F5_Vec3 *)(64 + p));
        enabled = 1;
        *((signed char *)(((char *)e) + 168)) = enabled;
        *((short *)(((char *)e) + 172)) = 33;
        *((signed char *)(((char *)e) + 169)) = 33;
        {
            signed char(*base)[16] = &e->work.frames;
            signed char *frame_write;
            signed char *frame_read;
            signed char *frames;
            unsigned int offset;
            i = 0;
            for (offset = 0, frames = *base, frame_read = frames, frame_write = frame_read;
                 i < part_count;) {
                *frame_write = rand() % 8;
                model_bank_bind_part_origin(
                    *((F5_Obj **)(((unsigned int)(&((F5_Obj *)e)->models)) + offset)), *frame_read,
                    9, effect_model_bank);
                (*((F5_Obj **)(((unsigned int)(&((F5_Obj *)e)->models)) + offset)))->active =
                    enabled;
                ((*((F5_Obj **)(((unsigned int)(&((F5_Obj *)e)->models)) + offset))))
                    ->head.model.flags = 15;
                i = i + 1, offset += 4;
                frame_read = frame_read + 1;
                frame_write = frame_write + 1;
            }
        }
    }
}
void effect_tick_four_frame_ring(e) F5_Obj *e;
{
    unsigned int frame_base = (unsigned int)&e->work.frames;
    long i;
    if (--e->delay <= 0) {
        e->delay = 5;
        for (i = 0; i < e->model_count; ++i) {
            if (++*(signed char *)(frame_base + i) > 3)
                *(signed char *)(i + frame_base) = 0;
            model_bank_bind_part_origin(e->models[i], *(signed char *)(i + frame_base), 19,
                                        effect_model_bank);
        }
    }
}
void effect_tick_owner_ring(effect) F5_Obj *effect;
{
    switch (effect->phase) {
    case 0:
        ++effect->phase;
        effect->subphase = 0;
        effect->timer = 60;
        effect->delay = 5;
    case 1:
        effect->position = effect->owner->position;
        effect_tick_four_frame_ring(effect);
        if (--effect->timer <= 0 || effect->owner->phase > 1 || effect->owner->subphase > 0)
            effect->phase = 99;
        break;
    default:
        object_destroy_and_unlink(effect);
        break;
    }
}

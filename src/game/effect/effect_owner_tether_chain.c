/* @unit 0c161830-0c161da4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define COPY3(d, s) (*(Vec3 *)(d) = *(Vec3 *)(s))
extern void object_destroy_and_unlink(char *);
extern void vector3_add(char *, char *, char *);
extern int collision_body_rising(char *);
extern void model_bank_bind_single_part(char *, int, int, int);
extern void matrix_extract_translation_vec3(char *, char *);
extern void vector3_subtract(char *, char *, char *);
extern float vector3_length(char *);
extern void vec3_scale_components(char *, float, float, float);
extern void matrix_select_stack(int);
extern char player_table[];
extern unsigned int game_frame_counter;
extern void matrix_load_extension_identity(void);
extern void matrix_set_bank_translation(char *);
extern float matrix_invert_lu_in_place(int);
extern float math_signed_sqrt(float);
extern int math_atan2_angle16(float, float);
extern int math_atan_angle16(float);
extern void player_sfx_play(int, int);
extern void matrix_transform_point_xyz(char *, char *);

typedef struct ModelPart ModelPart;
struct ModelPart {
    signed char visible;
    char pad01[5];
    short flags;
    char pad08[96];
    void *anchor;
    Vec3 position;
    int pitch, roll, yaw;
};
typedef struct {
    unsigned char kind;
    unsigned char pad1;
    short serial, clock, reserved;
} ParentIdentity;
typedef struct Owner Owner;
struct Owner {
    char pad0;
    signed char player;
    char pad02[0xa6];
    signed char visible;
    char padA9[3];
    unsigned short flags;
    char padAE[2];
    float opacity;
    char padB4[0x3714 - 0xb4];
    signed char present;
    char pad3715[0x389c - 0x3715];
    ParentIdentity identity[2];
    short clock;
};
typedef struct Tether Tether;
struct Tether {
    char pad0;
    signed char player;
    char pad02[2];
    void (*tick)(Tether *);
    char pad08[8];
    Owner *parent;
    signed char phase;
    char pad15[13];
    short sound_timer, parent_serial;
    char pad26[2];
    Vec3 position;
    char pad34[12];
    Vec3 scale;
    float slide, fall_speed;
    char pad54[80];
    int state;
    signed char visible, render_flags;
    char padaa[2];
    short blend;
    char padae[2];
    float opacity;
    char padb4[16];
    ModelPart *parts[5];
};
void effect_owner_tether_chain_tick(Tether *e)
{
    Owner *parent;
    char *player;
    ModelPart *node;
    ParentIdentity *identity = (parent = e->parent)->identity;
    Vec3 delta, anchor, next, previous;
    float ground, distance, span, horizontal, desired;
    float ground_bias;
    int stretched, i;
    if ((++identity)->kind != 36 || identity->serial != e->parent_serial || !parent->present) {
        object_destroy_and_unlink((char *)e);
        return;
    }
    {
        if (e->parent->flags & 0x400) {
            e->blend |= 0x400;
            e->opacity = e->parent->opacity;
        } else {
            e->blend &= 0xfbff;
            e->opacity = 1.0f;
        }
    }
    if ((e->visible = e->parent->visible) != 0) {
        if (e->parent->identity[1].clock < 60)
            e->visible = game_frame_counter & 1;
    }
    switch (span = 0.0f, e->phase) {
    case 0:
        ++e->phase;
        e->visible = 0;
        e->sound_timer = 0;
        break;
    case 1:
        ++e->phase;
        e->fall_speed = span;
        e->visible = 1;
    default:
        ground_bias = 25.0f;

        player = player_table + e->player * 0x3938;
        if (collision_body_rising(player))
            ground = F(player_table + e->player * 0x3938, 0x2c) + ground_bias;
        else
            ground = F(player_table + e->player * 0x3938, 0x168) + ground_bias;
        matrix_extract_translation_vec3((char *)e->parts[0] + 0x28, (char *)&anchor);
        stretched = 0;
        e->fall_speed -= 5.0f;
        e->slide -= 1.0f + 1.0f;
        e->position.y += e->fall_speed;
        if (e->position.y <= ground) {
            e->position.y = ground;
            e->fall_speed = span;
            e->slide = span;
        }
        vector3_subtract((char *)&next, (char *)&e->position, (char *)&anchor);
        distance = vector3_length((char *)&next);
        if (40.0f > distance) {
            if (distance != 0.0f) {
                span = 40.0f;
                distance = 40.0f / distance;
                vec3_scale_components((char *)&next, distance, distance, distance);
            } else {
                next.z = span;
                next.x = span;
                span = 40.0f;
                next.y = -40.0f;
            }
            vector3_add((char *)&e->position, (char *)&anchor, (char *)&next);
        } else if (distance > 120.0f) {
            span = 120.0f;
            distance = 120.0f / distance;
            vec3_scale_components((char *)&next, distance, distance, distance);
            vector3_add((char *)&e->position, (char *)&anchor, (char *)&next);
            stretched = 1;
        } else
            span = distance;
        matrix_select_stack(1);
        matrix_load_extension_identity();
        matrix_set_bank_translation((char *)&e->position);
        matrix_invert_lu_in_place(0);
        vector3_subtract((char *)&next, (char *)&anchor, (char *)&e->position);
        if (stretched) {
            {
                float x = next.x, y = next.y;
                horizontal = math_signed_sqrt(x * x + y * y);
            }
            if (horizontal == 0.0f)
                horizontal = -0.00001f;
            node = e->parts[1];
            node->yaw = math_atan2_angle16(next.x, -next.y);
            node->pitch = math_atan_angle16(-next.z / horizontal);
            if (--e->sound_timer <= 0) {
                player_sfx_play(e->player, 93);
                e->sound_timer = 40;
            }
        }
        COPY3(&previous, (char *)&e->position);
        for (i = 2; i < 5; ++i) {
            node = e->parts[i];
            matrix_extract_translation_vec3((char *)node + 0x28, (char *)&next);
            desired = ((4.1f - (float)i) / 4.0f) * span;
            next.y += e->slide;
            if (ground > next.y)
                next.y = ground;
            vector3_subtract((char *)&delta, (char *)&next, (char *)&anchor);
            distance = vector3_length((char *)&delta);
            if (distance > desired) {
                distance = desired / distance;
                vec3_scale_components((char *)&delta, distance, distance, distance);
                vector3_add((char *)&next, (char *)&anchor, (char *)&delta);
            }
            matrix_transform_point_xyz((char *)&next, (char *)&node->position);
            vector3_subtract((char *)&delta, (char *)&previous, (char *)&next);
            COPY3(&previous, &next);
            {
                float x = delta.x, y = delta.y;
                horizontal = math_signed_sqrt(x * x + y * y);
            }
            if (horizontal == 0.0f)
                horizontal = 0.000001f;
            node->yaw = math_atan2_angle16(delta.x, -delta.y);
            node->pitch = math_atan_angle16(-delta.z / horizontal);
        }
        break;
    }
}

typedef struct PlayerModelSlot {
    char *model;
    char pad04[0x3938 - 4];
} PlayerModelSlot;

extern int aux_model_bank;
extern PlayerModelSlot player_table_node15[];
extern int model_bank_get_part_count(int, int);
extern Tether *object_create_with_initializer(int, int, int);
extern void model_bank_bind_object_parts(Tether *, int, int);

Tether *effect_owner_tether_chain_spawn(Owner *parent)
{
    int count, i, j;
    Tether *obj;
    ModelPart *part, **slot;

    count = model_bank_get_part_count(35, aux_model_bank);
    if (count < 0)
        return 0;
    count = count + 3;
    if ((obj = object_create_with_initializer(5, 0, count)) != 0) {
        model_bank_bind_object_parts(obj, 35, aux_model_bank);
        for (i = 2, slot = &obj->parts[2], j = 1; i < count; i++, j = j + 1, slot++)
            model_bank_bind_single_part((char *)*slot, j, 68, aux_model_bank);
        obj->player = parent->player;
        obj->tick = effect_owner_tether_chain_tick;
        obj->visible = 1;
        obj->blend = 15;
        obj->render_flags = 64;
        obj->parent = parent;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->state = 0;
        part = obj->parts[0];
        part->roll = 0;
        part->yaw = 0;
        part->pitch = 0x4000;
        part->anchor = player_table_node15[parent->player].model + 40;
        matrix_extract_translation_vec3(part->anchor, (char *)&obj->position);
        part->visible = 1;
        part->flags = 15;
        part = obj->parts[1];
        part->position.x = part->position.y = part->position.z = 0.0f;
        part->anchor = (void *)(part->pitch = part->roll = part->yaw = 0);
        return obj;
    }
    return 0;
}

/* @unit 0c142a58-0c142e70 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
typedef struct {
    char pad0[6];
    unsigned short flags;
    char pad8[28];
    float draw_scale;
    char pad40[76];
    float slide;
    char pad120[12];
    float sx, sy, alpha;
} Part;
typedef struct Actor {
    signed char tag, id;
    char pad2[2];
    void (*update)(struct Actor *);
    char pad8[8];
    struct Actor *owner;
    signed char phase;
    char pad21[7];
    short timer, frame, delay, mode;
    char pad36[4];
    Vec3 position;
    int pitch, yaw, roll;
    Vec3 scale, velocity;
    char pad88[80];
    signed char visible, priority;
    char pad170[2];
    short flags;
    char pad174[18];
    int part_count;
    Part *parts[25];
    char pad296[9];
    signed char surface_hit, wall_hit;
    char pad307[69];
    Vec3 contact_normal;
    char pad388[640];
    int collided;
    char pad1032[20];
    Vec3 previous_position;
} Actor;
extern int effect_model_bank;
extern GamePlayer player_table[];
#define player_table ((char *)player_table) /* this unit's view */
extern int anchored_projectile_hand_parts[];
extern Vec3 anchored_projectile_offsets[];
extern int model_bank_get_part_count(int, int);
extern void *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(char *, int, int);
extern void object_destroy_and_unlink(char *);
extern void vector3_add(void *, void *, void *);
extern void vec3_transform_vector_with_matrix(void *, void *);
extern float vector3_normalize_and_get_length(void *);
extern void vec3_scale_components(void *, float, float, float);
extern void actor_select_player_animation(char *, int);
extern void collision_body_config_set(char *, int, int, int, int, int, int, int);
extern void smoke_puff_spawn_rgb_single(void *, float, float, float, float);
extern void player_sfx_play_at(int, int, void *);
extern void player_voice_play_at(void *, int, void *);
extern void vector3_subtract(void *, void *, void *);
extern float math_signed_sqrt(float);
extern int math_atan2_angle16(float, float);
extern int math_atan_angle16(float);
extern float vector3_dot_product(void *, void *);

void anchored_projectile_tick(Actor *p);

void anchored_projectile_spawn(char *parent, int flags, int kind, Vec3 *velocity, int mode)
{
    int count = model_bank_get_part_count(27, effect_model_bank);
    Actor *e;
    int i, anchor;
    Part *part;
    if (kind >= 0)
        e = (Actor *)object_create_with_initializer(1, 0, count);
    else
        e = (Actor *)object_create_with_initializer(5, 0, count);
    if (!e)
        return;
    model_bank_bind_object_parts((char *)e, 27, effect_model_bank);
    i = 0;
    while (i < e->part_count) {
        part = *(Part **)((char *)e->parts + i * 4);
        part->flags = 31;
        if (flags & 2)
            part->sx = part->sy = 1.0f;
        else
            part->sx = part->sy = 3.0f;
        part->alpha = 1.0f;
        ++i;
    }
    e->update = anchored_projectile_tick;
    e->id = ((Actor *)parent)->id;
    e->flags = 31;
    e->priority = 33;
    e->owner = (Actor *)parent;
    e->scale.x = e->scale.y = e->scale.z = 1.0f;
    e->mode = mode;
    flags &= 1;
    {
        char *offset = (char *)((Actor *)parent)->parts[anchored_projectile_hand_parts[flags]] + 40;
        e->position = anchored_projectile_offsets[flags];
        vec3_transform_vector_with_matrix(&e->position, offset);
    }
    e->velocity = *velocity;
    vector3_normalize_and_get_length(&e->velocity);
    vec3_scale_components(&e->velocity, 40.0f, 40.0f, 40.0f);
    if (kind >= 0) {
        actor_select_player_animation((char *)e, kind);
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        collision_body_config_set((char *)e, 1, 64, 0, 256, ~(1 << e->id), 0, -272);
    }
    e->timer = 60;
}

void anchored_projectile_tick(Actor *p)
{
    Vec3 delta, normal;
    Vec3 *prev = &p->previous_position;
    float length;
    switch (p->phase) {
    case 0:
        p->phase++;
        p->visible = 1;
        smoke_puff_spawn_rgb_single(&p->position, 1.0f, 1.0f, 1.0f, 1.0f);
        p->parts[1]->slide = -5.5f;
        p->parts[1]->alpha = 0.0f;
        p->parts[1]->flags |= 4096;
        if (p->mode == 0)
            player_sfx_play_at(p->id, 64, &p->position);
        else if (p->mode == 1)
            player_voice_play_at(player_table + p->id * 0x3938, 32, &p->position);
        *prev = p->position;
    case 1:
        vector3_subtract(&delta, &p->position, prev);
        length = math_signed_sqrt(delta.x * delta.x + delta.z * delta.z);
        p->yaw = math_atan2_angle16(delta.x, delta.z);
        if (length == 0.0f)
            length = 0.00001f;
        p->pitch = math_atan_angle16(-delta.y / length);
        *prev = p->position;
        if (p->surface_hit != 0 || p->wall_hit != 0) {
            goto impact;
        } else if (p->collided) {
            delta = p->contact_normal;
            if (vector3_normalize_and_get_length(&delta) != 0.0f) {
                normal = p->velocity;
                if (vector3_normalize_and_get_length(&normal) != 0.0f) {
                    if (-0.087155998f > vector3_dot_product(&delta, &normal)) {
                        player_sfx_play_at(p->id, 75, &p->position);
                    impact:
                        smoke_puff_spawn_rgb_single(&p->position, 1.0f, 1.0f, 1.0f, 1.0f);
                        object_destroy_and_unlink((char *)p);
                        break;
                    }
                }
            }
        }
        if (++p->frame <= 10) {
            p->parts[1]->alpha += 0.2f;
            if (p->parts[1]->sx > p->parts[1]->alpha)
                p->parts[1]->draw_scale = p->parts[1]->sx;
            else
                p->parts[1]->draw_scale = p->parts[1]->alpha;
        }
        if (--p->timer <= 0) {
            object_destroy_and_unlink((char *)p);
            return;
        }
        vector3_add(&p->position, &p->position, &p->velocity);
        break;
    }
}

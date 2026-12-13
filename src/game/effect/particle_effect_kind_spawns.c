/* @unit 0c15c344-0c15d044 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct {
    signed char active;
    char pad01[5];
    short flags;
    char pad08[16];
    float motion_x, motion_y, motion_z;
    char pad24[4];
    float matrix[16];
    void *attachment;
    Vec3 position;
    int roll, yaw, pitch;
    Vec3 scale;
} Model;
typedef struct {
    char pad00;
    signed char player;
    char pad02[34];
    short effect_delay;
    char pad26[100 - 38];
    float matrix[16];
    char pada4[196 - 164];
    Model *body;
    char padc8[1052 - 200];
    unsigned char attack;
    char pad41d[14220 - 1053];
    float scale;
} Owner;
typedef struct Effect {
    char active;
    signed char player, variant;
    char pad03;
    void (*update)(struct Effect *);
    char pad08[8];
    Owner *owner;
    char pad14[8];
    short timer, delay, frames, last_delay;
    char pad24[4];
    Vec3 position;
    char pad34[12];
    Vec3 scale;
    char pad4c[0x64 - 0x4c];
    float matrix[16];
    void *render_origin;
    signed char visible, priority;
    char padaa[2];
    short flags;
    char padae[6];
    float color_r, color_g, color_b;
    char padc0[4];
    struct {
        Model *m[8];
    } models;
} Effect;
typedef struct {
    Model *model;
    char pad[0x3938 - sizeof(Model *)];
} PlayerModel;
typedef struct {
    float scale;
    char pad[0x3938 - sizeof(float)];
} PlayerScale;
typedef struct {
    int heading;
    char pad[760 - sizeof(int)];
} PlayerView;
extern PlayerModel player_table_node2[], player_table_node18[];
extern PlayerScale player_table_scale[];
extern PlayerView player_camera_headings[];
extern int effect_model_bank, aux_model_bank;
extern int model_bank_get_part_count(int, int);
extern Effect *object_create_with_initializer(int, int, int);
extern void model_bank_bind_single_part(Model *, int, int, int);
extern void model_bank_bind_object_parts(Effect *, int, int);
extern void matrix_extract_origin_thunk(void *, Vec3 *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int rand(void);
extern void particle_effect_tick_bouncing_fragments(Effect *);
extern void particle_effect_tick_falling_fragments(Effect *);
extern void particle_effect_tick_target_pulse(Effect *);
extern void particle_effect_tick_aim_smoke_tip(Effect *);
extern void particle_effect_tick_flipbook_fade(Effect *);
extern void particle_effect_tick_detached_pop_blink(Effect *);
extern void particle_effect_tick_rising_sway(Effect *);
extern void effect_spin_and_scale_tick(Effect *);
extern void effect_three_model_motion_tick(Effect *);
extern void particle_effect_tick_aimed_flare_pulse(Effect *);
extern void particle_effect_tick_charge_aim_glow(Effect *);
extern void actor_tick_display_phase(Effect *);
extern void actor_tick_frame_phase(Effect *);

void particle_effect_spawn_by_kind(Owner *owner, Vec3 *pos, unsigned int kind)
{
    Effect *e;
    Model *p;
    unsigned int offset;
    int i;
    int found;
    float scale;

    switch (kind) {
    case 0:
        found = model_bank_get_part_count(28, aux_model_bank);
        if (found < 0)
            return;
        e = object_create_with_initializer(5, 0, 3);
        if (e != 0) {
            e->player = owner->player;
            e->variant = kind;
            e->update = particle_effect_tick_bouncing_fragments;
            e->visible = 1;
            e->flags = 31;
            e->priority = 33;
            e->scale.z = 1.0f;
            e->scale.y = 1.0f;
            e->scale.x = 1.0f;
            e->position = *pos;
            e->timer = 30;
            for (i = 0; i < 3; i++) {
                p = e->models.m[i];
                model_bank_bind_single_part(p, 1, 28, aux_model_bank);
                p->active = 1;
                p->flags = 63;
                p->position.x = 0.0f;
                p->position.z = 0.0f;
                p->position.y = 60.0f;
                p->scale.x = p->scale.y = p->scale.z = (float)(rand() % 4) / 10.0f + 0.7f;
                p->motion_x = ((float)(rand() % 40) - 20.0f) / 8.0f;
                p->motion_y = (float)(rand() % 10) + 10.0f;
                p->motion_z = ((float)(rand() % 40) - 20.0f) / 8.0f;
            }
        }
        break;
    case 1:
        found = model_bank_get_part_count(29, aux_model_bank);
        if (found < 0)
            return;
        e = object_create_with_initializer(5, 0, 3);
        if (e != 0) {
            e->player = owner->player;
            e->variant = kind;
            e->update = particle_effect_tick_falling_fragments;
            e->visible = 1;
            e->flags = 31;
            e->priority = 33;
            e->scale.z = 1.0f;
            e->scale.y = 1.0f;
            e->scale.x = 1.0f;
            e->position = *pos;
            e->timer = 0;
            for (i = 0; i < 3; i++) {
                p = e->models.m[i];
                model_bank_bind_single_part(p, 1, 29, aux_model_bank);
                p->active = 1;
                p->flags = 31;
                p->position.x = p->position.z = p->position.y = 0.0f;
                p->scale.x = p->scale.y = p->scale.z = (float)(rand() % 4) / 10.0f + 0.7f;
                p->motion_x = ((float)(rand() % 40) - 20.0f) / 10.0f;
                p->motion_y = ((float)(rand() % 40) - 20.0f) / 10.0f;
                p->motion_z = (float)(rand() % 15) + 10.0f;
            }
        }
        break;
    case 2:
        found = model_bank_get_part_count(46, effect_model_bank);
        if (found < 0)
            return;
        if ((e = object_create_with_initializer(5, 0, 1)) == 0)
            return;
        e->player = owner->player;
        e->variant = kind;
        e->update = particle_effect_tick_target_pulse;
        e->visible = 0;
        e->flags = 63;
        e->priority = 33;
        e->owner = owner;
        e->scale.x = e->scale.y = e->scale.z = owner->scale * 1.5f;
        e->timer = 0;
        p = e->models.m[0];
        model_bank_bind_single_part(p, 0, 46, effect_model_bank);
        p->active = 1;
        p->flags = 15;
        p->position.x = p->position.z = p->position.y = 0.0f;
        p->scale.x = p->scale.y = p->scale.z = 1.0f;
        break;
    case 3:
        found = model_bank_get_part_count(19, effect_model_bank);
        if (found < 0)
            return;
        if ((e = object_create_with_initializer(5, 0, 1)) == 0)
            return;
        e->player = owner->player;
        e->variant = kind;
        e->update = particle_effect_tick_aim_smoke_tip;
        e->visible = 1;
        e->flags = 63;
        e->priority = 33;
        e->owner = owner;
        matrix_extract_origin_thunk(player_table_node2[e->player].model->matrix, &e->position);
        e->scale.x = e->scale.y = e->scale.z = owner->scale * 1.5f;
        e->delay = e->timer = 0;
        p = e->models.m[0];
        model_bank_bind_single_part(p, 0, 19, effect_model_bank);
        p->active = 1;
        p->flags = 15;
        p->position.x = p->position.z = p->position.y = 0.0f;
        p->scale.x = p->scale.y = p->scale.z = 1.0f;
        break;
    case 4:
        found = model_bank_get_part_count(42, effect_model_bank);
        if (found < 0)
            return;
        if ((e = object_create_with_initializer(5, 0, 1)) == 0)
            return;
        e->player = owner->player;
        e->variant = kind;
        e->update = particle_effect_tick_flipbook_fade;
        e->visible = 1;
        e->flags = 15;
        e->priority = 33;
        e->owner = owner;
        e->position.x = e->position.y = e->position.z = 0.0f;
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        e->delay = e->timer = 0;
        p = e->models.m[0];
        model_bank_bind_single_part(p, 0, 42, effect_model_bank);
        p->active = 1;
        p->flags = 543;
        p->motion_z = p->motion_y = p->motion_x = 1.0f;
        p->attachment = e->owner->matrix;
        p->position.x = p->position.y = 0.0f;
        p->position.z = 10.0f;
        scale = (unsigned char)owner->attack == 37 ? 1.4f : 1.0f;
        p->scale.x = p->scale.y = p->scale.z = scale;
        break;
    case 5:
        found = model_bank_get_part_count(52, aux_model_bank);
        if (found < 0)
            return;
        if ((e = object_create_with_initializer(5, 0, found)) != 0) {
            e->player = owner->player;
            e->variant = kind;
            e->update = particle_effect_tick_detached_pop_blink;
            e->visible = 1;
            e->flags = 31;
            e->priority = 33;
            e->owner = owner;
            e->scale.x = e->scale.y = e->scale.z = player_table_scale[e->player].scale;
            e->delay = e->timer = 0;
            e->render_origin = player_table_node18[owner->player].model->matrix;
            model_bank_bind_object_parts(e, 52, aux_model_bank);
            p = e->models.m[0];
            p->active = 1;
            p->flags = 15;
            p->position.z = 0.0f;
            p->position.y = 0.0f;
            p->position.x = 0.0f;
            e->models.m[0]->roll += -14563;
            e->models.m[1]->roll += 29127;
            e->position.x = e->position.z = 0.0f;
            e->position.y = -30.0f;
        }
        break;
    case 6:
        found = model_bank_get_part_count(63, effect_model_bank);
        if (found < 0)
            return;
        if ((e = object_create_with_initializer(5, 0, found)) == 0)
            return;
        model_bank_bind_object_parts(e, 63, effect_model_bank);
        e->player = owner->player;
        e->variant = kind;
        e->update = particle_effect_tick_rising_sway;
        e->visible = 1;
        e->flags = 63;
        e->priority = 33;
        e->owner = owner;
        e->position = *pos;
        e->scale.x = e->scale.y = e->scale.z = 0.1f;
        e->timer = rand() % 30 + 50;
        e->delay = 0;
        p = e->models.m[0];
        p->active = 1;
        p->flags = 15;
        p->motion_z = p->motion_y = p->motion_x = 1.0f;
        p->scale.x = p->scale.y = p->scale.z = p->position.x = p->position.y = p->position.z = 0.0f;
        break;
    case 7:
        found = model_bank_get_part_count(74, effect_model_bank);
        if (found < 0)
            return;
        if ((e = object_create_with_initializer(5, 0, found)) == 0)
            return;
        model_bank_bind_object_parts(e, 74, effect_model_bank);
        e->player = owner->player;
        e->variant = kind;
        e->update = actor_tick_display_phase;
        e->visible = 1;
        e->flags = 15;
        e->priority = 33;
        e->position = *pos;
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        e->owner = owner;
        e->timer = 40;
        e->delay = 30;
        p = e->models.m[0];
        p->active = 0;
        p->flags = 63;
        p->position.y = player_table_scale[e->player].scale * 100.0f;
        p->scale.x = p->scale.y = p->scale.z = 0.5f;
        p->attachment = e->matrix;
        p = e->models.m[1];
        p->active = 1;
        p->flags = 63;
        p->position.y = player_table_scale[e->player].scale * 200.0f;
        p->position.x = math_sin_angle16(player_camera_headings[e->player].heading + 12288) * 80.0f;
        p->position.z = math_cos_angle16(player_camera_headings[e->player].heading + 12288) * 80.0f;
        p->scale.x = p->scale.y = p->scale.z = 0.5f;
        p->attachment = e->matrix;
        break;
    case 8:
        found = model_bank_get_part_count(24, effect_model_bank);
        if (found < 0)
            return;
        if ((e = object_create_with_initializer(5, 0, 1)) == 0)
            return;
        e->player = owner->player;
        e->variant = kind;
        e->update = actor_tick_frame_phase;
        e->visible = 1;
        e->flags = 15;
        e->priority = 33;
        e->owner = owner;
        e->timer = found;
        e->delay = 0;
        e->frames = 0;
        e->last_delay = owner->effect_delay;
        e->position.x = e->position.z = e->position.y = 0.0f;
        p = e->models.m[0];
        model_bank_bind_single_part(p, 0, 24, effect_model_bank);
        p->active = 1;
        p->flags = 63;
        p->scale.x = p->scale.y = p->scale.z = 0.4f;
        p->attachment = owner->body->matrix;
        p->position.x = p->position.z = 0.0f;
        p->position.y = 35.0f;
        break;
    case 9:
        found = model_bank_get_part_count(39, effect_model_bank);
        if (found < 0)
            return;
        if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
            e->player = owner->player;
            e->variant = kind;
            e->update = effect_spin_and_scale_tick;
            e->visible = 1;
            e->flags = 15;
            e->priority = 33;
            e->owner = owner;
            e->last_delay = owner->effect_delay;
            e->position.x = e->position.z = e->position.y = 0.0f;
            p = e->models.m[0];
            model_bank_bind_single_part(p, 0, 39, effect_model_bank);
            p->active = 1;
            p->flags = 31;
            p->scale.x = p->scale.y = p->scale.z = 1.0f;
            p->attachment = owner->body->matrix;
            p->position.x = p->position.z = 0.0f;
            p->position.y = 40.0f;
        }
        break;
    case 10:
        found = model_bank_get_part_count(28, aux_model_bank);
        if (found < 0)
            return;
        e = object_create_with_initializer(5, 0, 3);
        if (e != 0) {
            e->player = owner->player;
            e->variant = kind;
            e->update = effect_three_model_motion_tick;
            e->visible = 1;
            e->flags = 31;
            e->priority = 33;
            e->scale.x = e->scale.y = e->scale.z = 1.0f;
            e->position = *pos;
            e->timer = 7;
            for (i = 0; i < 3; i++) {
                p = e->models.m[i];
                model_bank_bind_single_part(p, 1, 28, aux_model_bank);
                p->active = 1;
                p->flags = 63;
                p->position.z = p->position.x = 0.0f;
                p->position.y = 40.0f;
                p->scale.x = p->scale.y = p->scale.z = (float)(rand() % 4) / 10.0f + 0.4f;
                p->motion_x = ((float)(rand() % 40) - 20.0f) / 4.0f;
                p->motion_y = (float)(rand() % 10) + 8.0f;
                p->motion_z = ((float)(rand() % 40) - 20.0f) / 4.0f;
            }
        }
        break;
    case 11:
    case 12:
        if ((e = object_create_with_initializer(5, 0, 2)) == 0)
            return;
        e->player = owner->player;
        e->variant = kind;
        e->update = particle_effect_tick_aimed_flare_pulse;
        e->visible = 1;
        e->flags = 15;
        e->priority = 33;
        e->owner = owner;
        e->delay = e->timer = 0;
        e->frames = 15;
        matrix_extract_origin_thunk(player_table_node2[e->player].model->matrix, &e->position);
        p = e->models.m[0];
        model_bank_bind_single_part(p, 0, 18, effect_model_bank);
        p->active = 1;
        p->flags = 63;
        p->scale.z = 0.0f;
        p->scale.y = 0.0f;
        p->scale.x = 0.0f;
        p->position.z = 0.0f;
        p->position.y = 0.0f;
        p->position.x = 0.0f;
        break;
    case 13:
        found = model_bank_get_part_count(113, aux_model_bank);
        if (found < 0)
            return;
        if ((e = object_create_with_initializer(5, 0, found)) != 0) {
            e->player = owner->player;
            e->variant = kind;
            e->update = particle_effect_tick_detached_pop_blink;
            e->visible = 1;
            e->flags = 31;
            e->priority = 33;
            e->owner = owner;
            e->scale.x = e->scale.y = e->scale.z = player_table_scale[e->player].scale * 0.55f;
            e->render_origin = player_table_node18[owner->player].model->matrix;
            model_bank_bind_object_parts(e, 113, aux_model_bank);
            p = e->models.m[0];
            p->active = 1;
            p->flags = 15;
            p->position.x = p->position.y = p->position.z = 0.0f;
            e->position.x = e->position.z = 0.0f;
            e->position.y = -35.0f;
        }
        break;
    case 14:
        found = model_bank_get_part_count(43, effect_model_bank);
        if (found < 0)
            return;
        if ((e = object_create_with_initializer(5, 0, 1)) == 0)
            return;
        e->player = owner->player;
        e->variant = kind;
        e->update = particle_effect_tick_charge_aim_glow;
        e->visible = 0;
        e->flags = 575;
        e->priority = 33;
        e->owner = owner;
        e->color_r = 1.0f;
        scale = 0.3f;
        e->color_b = e->color_g = scale;
        e->scale.x = e->scale.y = e->scale.z = owner->scale * 1.0f;
        e->timer = 0;
        p = e->models.m[0];
        model_bank_bind_single_part(p, 0, 43, effect_model_bank);
        p->active = 1;
        p->flags = 15;
        p->position.x = p->position.z = p->position.y = 0.0f;
        p->scale.x = p->scale.y = p->scale.z = 1.0f;
        break;
    }
}

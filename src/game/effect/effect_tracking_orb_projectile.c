/* @unit 0c1675dc-0c167f94 @fill 00 -extra=a=400 */

#include "ps2_effect.h"
typedef Ang3 Angles;
typedef struct {
    EffectObject effect;
    char pad104[300 - sizeof(EffectObject)];
    short collision_count, life;
    char pad130[1];
    signed char sound_trigger;
    char pad132[1028 - 306];
    int contact;
} Projectile;
typedef struct {
    char pad0[0x3760];
    signed char *model;
    char pad3764[0x380c - 0x3764];
    EffectVector position;
    char tail[0x3938 - (0x380c + sizeof(EffectVector))];
} PlayerEntry;
extern PlayerEntry player_table[];
extern EffectVector effect_tracking_orb_unit_scale, effect_tracking_orb_zero_velocity;
extern EffectVector effect_tracking_orb_flash_scales[], effect_tracking_orb_ring_scales[];
extern EffectColor effect_tracking_orb_colors[];
extern int effect_tracking_orb_timings[];
typedef struct {
    char pad[1740];
    void **slot;
} RenderCtx;
extern int effect_model_bank;
#define effect_model_bank ((RenderCtx *)effect_model_bank) /* this unit's view */
extern unsigned int game_frame_counter;
extern const EffectVector effect_tracking_orb_offset_a, effect_tracking_orb_offset_b,
    effect_tracking_orb_offset_c, effect_tracking_orb_offset_d;
extern int effect_tracking_orb_launch_yaw;
extern void render_spawn_owner_attachment(int, void *, void *, void *, int, int, EffectVector *,
                                          EffectVector *);
extern void object_destroy_and_unlink(EffectObject *);
extern void actor_select_default_animation(EffectObject *, int);
extern void collision_body_config_set(EffectObject *, int, int, int, int, int, int, int);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int rand(void);
extern int model_bank_bind_single_part(EffectPart *, int, int, RenderCtx *);
extern void interp_vec3_linear(EffectVector *, const EffectVector *, const EffectVector *, int, int,
                               int);
extern void interp_float4_linear(EffectColor *, const EffectColor *, const EffectColor *, int, int,
                                 int);
extern void vector3_add(EffectVector *, EffectVector *, EffectVector *);
extern EffectObject *object_create_with_initializer(int, int, int);
extern void smoke_puff_spawn_rgb_single(EffectVector *, float, float, float, float);
extern void effect_spawn_tilted_burst(int, EffectVector *, Angles *, int);
extern int math_atan2_angle16(float, float);
extern float math_signed_sqrt(float);
extern void matrix_load_extension_identity(void);
extern void matrix_rotate_xz_by_angle(int);
extern void matrix_rotate_x_axis(int);
extern void matrix_transform_point_xyz(EffectVector *, EffectVector *);

void effect_tracking_orb_read_owner_position(int player, EffectVector *out)
{
    *out = player_table[player].position;
}

void effect_tracking_orb_flash_tick(EffectObject *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        model_bank_bind_single_part(e->part[0], 4, 82, effect_model_bank);
        e->visible = 1;
        e->flags = 47;
        e->priority = 33;
        e->part[0]->active = 1;
        e->part[0]->flags = 543;
        e->part[0]->angle_z =
            (int)((float)((rand() % 4) * 30 / 4) * 65536.0f / 360.0f + 0.5f) & 65535;
        e->part[0]->color = effect_tracking_orb_colors[0];
    case 1:
        if (e->frame <= effect_tracking_orb_timings[0])
            interp_vec3_linear(&e->part[0]->scale, &effect_tracking_orb_flash_scales[1],
                               &effect_tracking_orb_flash_scales[0], e->frame,
                               effect_tracking_orb_timings[0], 0);
        if (e->frame >= effect_tracking_orb_timings[1] &&
            e->frame <= effect_tracking_orb_timings[0])
            interp_float4_linear(&e->part[0]->color, &effect_tracking_orb_colors[1],
                                 &effect_tracking_orb_colors[0], e->frame,
                                 effect_tracking_orb_timings[0], effect_tracking_orb_timings[1]);
        if (++e->frame > effect_tracking_orb_timings[0])
            e->phase = 3;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_tracking_orb_ring_tick(EffectObject *e)
{
    EffectColor color;
    EffectVector scale, position;
    switch (e->phase) {
    case 0:
        e->phase++;
        model_bank_bind_single_part(e->part[0], 4, 82, effect_model_bank);
        e->visible = 1;
        e->flags = 15;
        e->priority = 33;
        e->part[0]->active = 1;
        e->part[0]->flags = 543;
        e->part[0]->angle_z =
            (int)((float)((rand() % 4) * 30 / 4) * 65536.0f / 360.0f + 0.5f) & 65535;
        e->part[0]->color = effect_tracking_orb_colors[0];
    case 1:
        if (e->frame % effect_tracking_orb_timings[2] == 0) {
            position = e->part[0]->position;
            scale = e->part[0]->scale;
            color = e->part[0]->color;
            model_bank_bind_single_part(e->part[0], e->timer, 82, effect_model_bank);
            e->part[0]->position = position;
            e->part[0]->scale = scale;
            e->part[0]->color = color;
            e->timer++;
            e->timer &= 3;
        }
        if (e->frame <= effect_tracking_orb_timings[2] * 4)
            interp_vec3_linear(&e->part[0]->scale, &effect_tracking_orb_ring_scales[1],
                               &effect_tracking_orb_ring_scales[0], e->frame,
                               effect_tracking_orb_timings[2] * 4, 0);
        if (e->frame >= effect_tracking_orb_timings[1] &&
            e->frame <= effect_tracking_orb_timings[0])
            interp_float4_linear(
                &e->part[0]->color, &effect_tracking_orb_colors[1], &effect_tracking_orb_colors[0],
                e->frame, effect_tracking_orb_timings[2] * 4, effect_tracking_orb_timings[1]);
        if (++e->frame > effect_tracking_orb_timings[2] * 4)
            e->phase = 3;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_tracking_orb_spawn_flares(signed char owner, EffectVector *position, Angles *rotation)
{
    EffectObject *e;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        e->player = owner;
        e->callback = (int)effect_tracking_orb_flash_tick;
        e->position = *position;
    }
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        e->player = owner;
        e->callback = (int)effect_tracking_orb_ring_tick;
        e->position = *position;
        *(Angles *)&e->rotation_x = *rotation;
    }
}

void *effect_tracking_orb_create(int owner, EffectVector *position, Angles *rotation, int colliding)
{
    EffectObject *e;
    float speed, vy;
    int mask;
    if (owner < 0)
        mask = 15;
    else
        mask = ~(1 << owner);
    if (colliding) {
        if ((e = object_create_with_initializer(1, 0, 1)) != 0) {
            actor_select_default_animation(e, 54);
            collision_body_config_set(e, 3, 9, 0, 256, mask, mask, -16);
            e->position = *position;
            *(Angles *)&e->rotation_x = *rotation;
            speed = 10.0f;
            vy = 0.0f;
            e->velocity.x = speed * math_sin_angle16(rotation->y);
            e->velocity.z = speed * math_cos_angle16(rotation->y);
            e->velocity.y = vy;
            e->acceleration.y = 0.0f;
            e->scale = effect_tracking_orb_unit_scale;
            return e;
        }
    } else {
        if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
            e->position = *position;
            *(Angles *)&e->rotation_x = *rotation;
            speed = 20.0f;
            vy = 0.0f;
            e->velocity.x = speed * math_sin_angle16(rotation->y);
            e->velocity.z = speed * math_cos_angle16(rotation->y);
            e->velocity.y = vy;
            e->acceleration.y = 0.0f;
            e->scale = effect_tracking_orb_unit_scale;
            return e;
        }
    }
    return 0;
}

void effect_tracking_orb_tick(register Projectile *p)
{
    EffectVector target, velocity;
    int angle;
    register int delta;
    register float distance;
    switch (p->effect.phase) {
    case 0:
        p->effect.phase = 1;
        p->effect.visible = 1;
        p->effect.flags = 15;
        p->effect.priority = 33;
        p->effect.part[0]->active = 1;
        p->effect.part[0]->flags = 31;
        p->effect.scale = effect_tracking_orb_unit_scale;
        p->effect.part[0]->scale = effect_tracking_orb_unit_scale;
        p->effect.part[0]->scale.x = 1.0f;
        p->effect.part[0]->scale.y = 1.0f;
        p->effect.part[0]->scale.z = 1.0f;
        p->collision_count = 0;
        p->life = 240;
        p->effect.delay = player_table[p->effect.player].model[1];
        /* fall through */
    case 1:
        if ((game_frame_counter & 7) == 0)
            actor_select_default_animation(&p->effect, 54);
        if (p->sound_trigger) {
            smoke_puff_spawn_rgb_single(&p->effect.position, 1.0f, 1.0f, 1.0f, 1.0f);
            effect_spawn_tilted_burst(p->effect.player, &p->effect.position,
                                      (Angles *)&p->effect.rotation_x, 2);
        }
        if (p->contact) {
            effect_spawn_tilted_burst(p->effect.player, &p->effect.position,
                                      (Angles *)&p->effect.rotation_x, 2);
            p->effect.counter++;
        } else if (p->effect.counter > 0)
            p->effect.counter--;
        p->effect.part[0]->angle_z += 3277;
        effect_tracking_orb_read_owner_position(p->effect.player, &target);
        target.y += 100.0f;
        target.x -= p->effect.position.x;
        target.y -= p->effect.position.y;
        target.z -= p->effect.position.z;
        if (target.z == 0.0f)
            target.z = 0.000001f;
        angle = math_atan2_angle16(target.x, target.z) & 65535;
        if (angle - p->effect.rotation_y > 32768)
            angle -= 65536;
        if (angle - p->effect.rotation_y < -32768)
            angle += 65536;
        delta = angle - p->effect.rotation_y;
        if (delta >= 0) {
            if (delta > 512)
                delta = 512;
        } else if (delta < -512)
            delta = -512;
        p->effect.rotation_y += delta;
        p->effect.rotation_y &= 65535;
        distance = math_signed_sqrt(target.x * target.x + target.z * target.z);
        if (distance == 0.0f)
            distance = 0.000001f;
        angle = math_atan2_angle16(-target.y, distance) & 65535;
        if (angle - p->effect.rotation_x > 32768)
            angle -= 65536;
        if (angle - p->effect.rotation_x < -32768)
            angle += 65536;
        delta = angle - p->effect.rotation_x;
        if (delta >= 0) {
            if (delta > 512)
                delta = 512;
        } else if (delta < -512)
            delta = -512;
        p->effect.rotation_x += delta;
        p->effect.rotation_x &= 65535;
        matrix_load_extension_identity();
        velocity = effect_tracking_orb_zero_velocity;
        velocity.z = 30.0f;
        matrix_rotate_xz_by_angle(p->effect.rotation_y);
        matrix_rotate_x_axis(p->effect.rotation_x);
        matrix_transform_point_xyz(&velocity, &p->effect.velocity);
        vector3_add(&p->effect.position, &p->effect.position, &p->effect.velocity);
        if (p->effect.counter > 10) {
            p->effect.phase = 2;
            return;
        }
        if (++p->effect.frame > 100) {
            p->effect.phase = 2;
            return;
        }
        break;
    case 2:
        object_destroy_and_unlink(&p->effect);
        break;
    }
}

void effect_tracking_orb_launch(int id, EffectVector *position, Angles *rotation)
{
    Angles rot;
    EffectVector a, b, c, d;
    EffectObject *p;
    int *yaw;
    a = effect_tracking_orb_offset_a;
    b = effect_tracking_orb_offset_b;
    c = effect_tracking_orb_offset_c;
    d = effect_tracking_orb_offset_d;
    yaw = &effect_tracking_orb_launch_yaw;
    rot = *rotation;
    rot.y += *yaw;
    p = (EffectObject *)effect_tracking_orb_create(id, position, &rot, 1);
    if (p) {
        model_bank_bind_single_part(p->part[0], 5, 82, effect_model_bank);
        p->player = id;
        p->callback = (int)effect_tracking_orb_tick;
        render_spawn_owner_attachment(id, p->pad64, p, *effect_model_bank->slot, 100, 104, &a, &b);
        render_spawn_owner_attachment(id, p->pad64, p, *effect_model_bank->slot, 100, 104, &c, &d);
        effect_tracking_orb_spawn_flares(p->player, &p->position, (Angles *)&p->rotation_x);
    }
}
